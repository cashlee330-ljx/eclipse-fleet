"""Rebuild original Y-up, X-forward, full-resolution GLB assets.
Run python3 export_models.py [output_directory]. Requires g++ and numpy.
"""
import json, os, struct, subprocess, sys, tempfile, zlib
from pathlib import Path
import numpy as np
HERE=Path(__file__).resolve().parent

def ramp_png():
    # An embedded linear-filtered black/white ramp carries stellar intensity
    # via a single per-face U coordinate instead of 656 material slots.
    def chunk(tag,b):
        return struct.pack('>I',len(b))+tag+b+struct.pack('>I',zlib.crc32(tag+b))
    return (b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',2,2,8,2,0,0,0))
            +chunk(b'IDAT',zlib.compress((bytes(4)+bytes([255]*3))*2))+chunk(b'IEND',b''))

def export(data,name,path):
    src=np.frombuffer(data,dtype='=f4').reshape(-1,13)
    assert np.isfinite(src).all()
    label={'human':'Cormorant','alien':'Corona'}[name]
    prim=[]
    g=dict(asset={'version':'2.0','generator':'Eclipse ship exporter'},scene=0,
           scenes=[dict(nodes=[0])],nodes=[dict(name=label,mesh=0)],
           meshes=[dict(name=label,primitives=prim)],materials=[],bufferViews=[],accessors=[],
           extensionsUsed=['KHR_materials_emissive_strength'])
    buf=bytearray()
    def view(raw):
        v=dict(buffer=0,byteOffset=len(buf),byteLength=len(raw))
        buf.extend(raw)
        buf.extend(bytes(-len(buf)%4))
        g['bufferViews'].append(v)
        return len(g['bufferViews'])-1
    def acc(a):
        a=np.asarray(a,dtype='<f4')
        assert np.isfinite(a).all()
        ix=view(a.tobytes())
        g['bufferViews'][ix]['target']=34962
        g['accessors'].append(dict(bufferView=ix,componentType=5126,count=len(a),type='VEC'+str(a.shape[1]),
                                   min=a.min(0).tolist(),max=a.max(0).tolist()))
        return len(g['accessors'])-1
    rgb8=np.rint(src[:,9:12]*255).astype(int)
    groups={}
    for j,(r,c,b) in enumerate(rgb8.tolist()):
        glow=float(src[j,12])
        if (r,c,b)==(255,125,10) and name=='alien':glow='core'
        groups.setdefault(((r,c,b),glow),[]).append(j)
    for (rgb,lamp),indices in groups.items():
        rows=src[indices]
        pos=rows[:,:9].reshape(-1,3,3).astype('f8')
        n=np.cross(pos[:,1]-pos[:,0],pos[:,2]-pos[:,0])
        length=np.linalg.norm(n,axis=1)
        assert np.all(length>0)
        n=(n/length[:,None]).repeat(3,axis=0)
        attr=dict(POSITION=acc(pos.reshape(-1,3)),NORMAL=acc(n))
        x=np.array(rgb)/255
        color=np.where(x<=0.04045,x/12.92,((x+.055)/1.055)**2.4)
        mat=dict(name=('%02X%02X%02X'%rgb)+(' / emission '+str(lamp) if lamp else ''),doubleSided=True,
                 pbrMetallicRoughness=dict(baseColorFactor=[*color,1.],metallicFactor=.1 if lamp else .6,
                                            roughnessFactor=.31 if name=='alien' else .41))
        if lamp:
            if lamp=='core':
                lamp=4.
                g['images']=[dict(bufferView=view(ramp_png()),mimeType='image/png')]
                g['textures']=[dict(sampler=0,source=0)]
                g['samplers']=[dict(wrapS=33071,wrapT=33071,minFilter=9729,magFilter=9729)]
                mat['emissiveTexture']={'index':0}
                uv=np.full((len(rows),2),.5)
                uv[:,0]=.25+.5*rows[:,12]/lamp
                attr['TEXCOORD_0']=acc(uv.repeat(3,axis=0))
            mat['emissiveFactor']=color.tolist()
            mat['extensions']={'KHR_materials_emissive_strength':{'emissiveStrength':lamp}}
        prim.append(dict(attributes=attr,material=len(g['materials']),mode=4))
        g['materials'].append(mat)
    g['buffers']=[dict(byteLength=len(buf))]
    meta=json.dumps(g,separators=(',',':'),allow_nan=False).encode()
    meta+=b' '*(-len(meta)%4)
    glb=struct.pack('<4sIIII',b'glTF',2,28+len(meta)+len(buf),len(meta),0x4e4f534a)+meta+struct.pack('<I4s',len(buf),b'BIN\0')+buf
    path.write_bytes(glb)
    raw=path.read_bytes()
    assert struct.unpack_from('<4sII',raw)==(b'glTF',2,len(raw))
    check=json.loads(raw[20:20+len(meta)])
    assert sum(check['accessors'][p['attributes']['POSITION']]['count'] for p in check['meshes'][0]['primitives'])==3*len(src)
    print(path, len(src),'triangles',len(prim),'materials',len(raw),'bytes')

if __name__=='__main__':
    out=Path(sys.argv[1]) if len(sys.argv)>1 else HERE.parent/'work'
    out.mkdir(exist_ok=True,parents=True)
    with tempfile.TemporaryDirectory(dir=out) as d:
        exe=Path(d)/'mesh'
        subprocess.run([os.getenv('CXX','g++'),'-std=c++17',str(HERE/'export_models.cpp'),'-o',str(exe)],check=True)
        for name in ['human','alien']:
            export(subprocess.check_output([str(exe),name]),name,out/(name+'.glb'))
