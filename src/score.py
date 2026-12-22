"""Eclipse. Original score in D minor. Run with Python 3, scipy, numpy and ffmpeg."""
import re, subprocess
from pathlib import Path
import numpy as np
from scipy import signal as sig, ndimage
from scipy.io import wavfile
ROOT=Path(__file__).resolve().parents[1]/'work'
ROOT.mkdir(exist_ok=True)
sr=48000
N=sr*46
R=np.random.default_rng(41870)
rand=R.uniform
pi=np.pi
sin=np.sin
exp=np.exp
def time(d): return np.arange(round(sr*d))/sr
def hz(n): return 440*2**((n-69)/12)
def new():return np.zeros((2,N),np.float32)
strings,horns,drums,pulse,hall,fx=[new() for _ in range(6)]
def filt(x,a,b):
    return sig.sosfilt(sig.butter(2,[a,b],'bandpass',fs=sr,output='sos'),x)
def noise(t,a,b):
    y=filt(R.normal(size=len(t)),a,b)
    return y/(np.std(y)+1e-8)
def env(t,a,b):return np.clip(np.minimum(t/a,(t[-1]-t)/b),0,1)
def add(bus,s,x,v,p=0,r=0):
    k=round(s*sr)
    if k<0: x=x[-k:]; k=0
    x=x[:N-k]
    y=v*x*np.sqrt([[1-p],[1+p]])
    bus[:,k:k+len(x)]+=y
    if r: hall[:,k:k+len(x)]+=r*y

# Instrument-specific partial spectra. Resonant peaks represent the body, bell or vowel.
tables={}
def table(n,kind):
    key=n,kind
    if key in tables:return tables[key]
    f=hz(n)
    h=np.arange(1,1+int(10700/f))
    fr=h*f
    def peak(a,q):return exp(-.5*((fr-a)/q)**2)
    if kind=='horn':
        a=(1+1.8*peak(525,244)+1.1*peak(1040,380))*h**-.86*exp(-fr/2700)
    elif kind=='voice':
        a=(.1+1.6*peak(720,143)+.97*peak(1180,165)+.22*peak(2580,180))*h**-.67
    else:
        a=(.7+1.21*peak(480,183)+.7*peak(1000,277)+1.6*peak(2450,570))*h**-.8*exp(-fr/5300)
    fft=np.zeros(2049,complex)
    fft[h]=a*np.exp(1j*(pi*.5+R.normal(0,.44,len(a))))
    x=np.fft.irfft(fft)
    tables[key]=(x/np.std(x)).astype(np.float32)
    return tables[key]
def play(s,n,d,v=1,k='bow',p=0):
    short=k=='spic'
    brass=k=='horn'
    voice=k=='voice'
    a,b=(.016,.086) if short else ((.18,.32) if voice else (.062,.18) if brass else (.088,.22))
    t=time(d+.72*b)
    e=env(t,min(d*.24,a),b)**1.24
    if short:e*=exp(-t/(d*.71))
    else:
        e*=.78+.22*sin(pi*t/d)
        # Individual desks lean into the middle of a note, then ease back.
        e*=1+.038*sin(2*pi*t*rand(2.3,3.5)+rand(0,6))
        if brass:e*=.87+.13*np.minimum(t/.19,1)
    # Rosin, valve and breath energy decays faster than the pitched body.
    if not voice:
        if brass:
            transient=noise(t,460,2660)*(.032+.131*exp(-t/.075))
        else:
            transient=noise(t,1050,6040)*(.044+(.25 if short else .16)*exp(-t/.04))
        add(horns if brass else strings,s,transient*e,.05*v,p,.31)
    f=hz(n)
    wave=table(n,k)
    for j in [-1,1]:
        z=0
        for m in [-1,1]:
            cents=rand(2,9)*j+rand(1,7)*m
            rate=rand(4,6.1)
            depth=.003 if brass else .007
            angle=rand(0,2*pi)
            # The vibrato blooms after the initial consonant.
            theta=2*pi*t*rate+angle+.22*sin(t*7+angle)
            u=t*2**(cents/1200)+depth*(.32+.68*np.minimum(t/.23,1))*sin(theta)/(2*pi*rate)
            u+=.00015*sin(8*t+angle*1.4)
            u+=.0011*exp(-t/.036) if brass else .00028*exp(-t/.046)
            z=z+wave[((4096*f*u+rand(0,4096)).astype('i4'))%4096]
        if brass:
            z=.70*z+.067*np.tanh(z*1.4)*z
        if not short:
            # Softer beginnings and tails, a brighter sustained core.
            tone=sig.lfilter([.19],[1,-.81],z)
            blend=(.52 if brass else .39)*(1-e)
            z+=blend*(tone-z)
        vol=.040 if brass else .022 if voice else .038 if short else .025
        add(horns if brass else strings,s,z*e,v*vol,p+j*(.22 if brass else .32),.59 if voice else .31 if short else .42)
def chord(s,notes,d,v=1,k='bow'):
    for n in notes: play(s+rand(0,.019),n,d,v,k,np.clip((62-n)/56,-.45,.45))
def line(s,seq,v=1,double=False):
    for n,d in seq:
        if n:
            play(s,n,d,v,'horn',.16)
            if double:play(s+.025,n+12,d,v*.71,'bow',-.35)
        s+=d
def low(s,n,d,v=1):
    t=time(d+.13)
    p=2*pi*hz(n)*(t-.00048*exp(-t/.034))
    x=sin(p)+.36*sin(2*p+.2)+.19*sin(3*p)+.12*sin(5*p)
    add(pulse,s,np.tanh(1.19*x)*env(t,.043,.174),v*.212)
def bell(s,n,v=1,p=0):
    t=time(2.7)
    y=sum(a*sin(t*2*pi*hz(n)*f)*exp(-t/l) for a,f,l in [(1,1,.58),(.34,2.01,.28),(.16,3.058,.217),(.075,5.28,.093)])
    add(pulse,s,y*env(t,.004,.24),v*.095,p,.73)
def drum(s,v=1,n=0):
    t=time(1.23)
    f=[49,83,129][n]
    a=2*pi*(f*t+1.91*(1-exp(-t/.023))+.57*(1-exp(-t/.0022)))
    z=sum(sin(a*k)*exp(-t*(4.7+1.61*n)*k**.73)*b for k,b in [(1,.79),(1.56,.42),(2.14,.22),(3.08,.19),(4.61,.1)])
    z+=noise(t,350,3110)*.27*exp(-t/.021)+noise(t,115,650)*.24*exp(-t/.094)
    add(drums,s,np.tanh(1.34*z)*env(t,.00047,.22),v*[.515,.36,.245][n],rand(-.4,.4) if n else 0,.31)
def sn(s,v=1):
    t=time(.32)
    z=(sin(2*pi*189*t)+.6*sin(2*pi*335*t))*exp(-t/.055)
    z+=noise(t,1280,8400)*exp(-t/.069)+.76*noise(t,440,2400)*exp(-t/.039)
    add(drums,s,z*env(t,.00067,.033),v*.119,.17,.37)
def crash(s,v=1):
    t=time(2.4)
    for p in [-.72,.72]:
        z=noise(t,2300,12300)*exp(-t/.57)+noise(t,700,7500)*exp(-t/.165)
        add(drums,s,z*env(t,.005,.25),v*.046,p,.49)
def swell(s,d,v=1):
    t=time(d)
    for p in [-.75,.75]:
        z=noise(t,200,1450)*.8+noise(t,1200,9400)
        add(drums,s,z*env(t,d*.99,.029)**3,v*.064,p,.31)

# Narrative effects: deep-space transients, targeting pulses, scan, reactor.
def boom(s,v=1):
    t=time(2.6)
    a=2*pi*(31*t+15*(1-exp(-t/.39))+3*(1-exp(-t/.035)))
    z=(sin(a)+.41*sin(2*a)+.21*sin(3*a))*exp(-t/.61)
    add(fx,s,z*env(t,.003,.31),v*.44)
    for p in [-.74,.74]:
        z=noise(t,76,690)*exp(-t/.375)+.42*noise(t,550,4800)*exp(-t/.16)
        add(fx,s,z*env(t,.003,.45),v*.14,p)
def ping(s,n,v=1,p=0):
    t=time(.35)
    f=hz(n)
    z=sin(2*pi*f*(t+.0012*exp(-t/.004)))+.21*sin(4*pi*f*t)
    z=z*exp(-t/.05)+noise(t,780,6900)*exp(-t/.005)
    add(fx,s,z*env(t,.00025,.026),v*.126,p)
def fly(s,d,v=1,side=1,rise=False):
    t=time(d)
    x=t/d
    p=side*(x*1.8-.9)
    u=x if rise else 1-x
    a=2*pi/sr*np.cumsum(54*2**(u*2.67))
    z=sin(a)+.5*sin(2*a+.53*sin(a*3))+.2*sin(5*a)
    for j in [-1,1]:
        wind=noise(t,90,870)+.4*noise(t,940,5850)
        y=(wind+.83*z)*(.53+j*p*.5)*env(t,d*(.94 if rise else .4),d*(.07 if rise else .6))**1.73
        add(fx,s,y,v*.174,j*.91)
boom(.01,1.14)
fly(.09,1.1,.76)
fly(2.44,1.56,.81,-1,True)
for s,n in [(4,74),(4.125,81),(5.5,77),(6,81),(7,74),(8.5,85)]:
    ping(s,n,.92,rand(-.55,.55))
for s,side in [(4.35,1),(6.3,-1)]:
    fly(s,1.52,.57,side,True)
    for i in range(11):ping(s+.12*i,62+i,.44,side*(i*.13-.65))
boom(9,.85)
for i in range(3):
    fly(9+i*1.41,1.27,.64,(-1)**i,True)
    for k in range(6):ping(9.24+i*1.41+.039*k,75+2*k,.46,(-1)**i*.4)
boom(14,1.02)
fly(14.22,2.84,.95,-1)
fly(16.24,1.76,.85,1,True)
for i in range(8):
    ping(18+i*.5,69+3*(i%3),.86,(-1)**i*.52)
    fly(18+i*.5,.56,.63,(-1)**i)
for i in range(3):
    ping(22+i,81,.97)
    ping(22.09+i,81,.74)
fly(21.74,2.87,1.24,1,True)
fly(22.63,1.99,.98,-1,True)

# A wide orbital drone. Slight unison beating and modulated upper partials.
def nebula(s,d,n,v=1):
    t=time(d)
    f=hz(n)
    for j in [-1,1]:
        a=2*pi*f*t*(1+.004*j)
        z=sin(a+.55*sin(2*a)*sin(t*2))+.56*sin(2*a+.72*sin(3*a))+.3*sin(4.01*a)
        z+=.16*noise(t,140,2040)*(.5+.5*sin(t*4.05+j*.8))
        add(pulse,s,z*env(t,.41,.64),.053*v,j*.78,.54)
def gong(s,n,v=1):
    t=time(3.71)
    for j in [-1,1]:
        a=2*pi*hz(n)*(1+j*.0023)*(t+.011*exp(-t/.23))
        z=sum(g*sin(k*a+.17*sin(k*a*1.41))*exp(-t*.76*k**.35) for k,g in
              [(1,.86),(1.59,.48),(2.24,.26),(3.06,.41),(5.45,.23),(7.77,.12),(10.8,.08)])
        add(pulse,s,z*env(t,.046,.249),.078*v,j*.66,.62)
def ost(s,notes,d,v=1,fast=False):
    for i in range(round(d*4)):
        j=[0,2,1,2,0,2,3,2][i%8]
        loc=s+.25*i+rand(-.005,.004)
        vel=v*[1.13,.68,.81,.7,1,.81,.93,.64][i%8]
        play(loc,notes[j],.202,vel,'spic',.32)
        if fast:
            play(loc+.123,notes[(j+1)%4]+12,.107,v*.53,'spic',-.29)
            if i%2==0: play(loc,notes[0]-12,.168,vel*.68,'spic',.21)
def breathe(s,d,n,notes,v=1,fast=False):
    low(s,n,d,v*.86)
    chord(s,notes[1:]+[notes[0]+24],d,.79*v)
    ost(s,notes,d,v,fast)
def military(s,d,v=1,full=False):
    for i in range(round(d*8)):
        t=s+i*.125
        j=i%16
        if j in [0,6,8,11,14]:
            drum(t,v*{0:1,6:.68,8:.93,11:.61,14:.59}[j],0 if j in (0,8) else 1)
        if j in (4,12):
            drum(t,v*.61,2)
            sn(t-.023,v*.34)
            sn(t,.77*v)
        if full and j in (2,3,5,9,13,15):
            sn(t+rand(.001,.009),v*rand(.15,.31))
        if full and j in [1,7,10,13,15]:drum(t+.009,v*.48,2)
def hit(s,v=1):
    crash(s,.83*v)
    drum(s,v)
    drum(s+.022,.71*v,1)

# Harmonic vocabulary. The lower tuple supplies the ostinato; melody is separate.
dm=[38,45,50,53]
bb=[34,41,46,50]
gm=[43,50,55,58]
F=[41,48,53,57]
C=[36,43,48,52]
A=[45,52,57,61]
eb=[39,46,51,55]

# A pulsing sequencer appears only while the fleet is being built.
def sequencer(s,n,d,v,p):
    t=time(d)
    a=2*pi*t*hz(n)
    z=sin(a+1.17*exp(-t/.047)*sin(a*2.002))+.27*sin(a*2.01)
    z*=env(t,.004,.04)*exp(-t/.074)
    add(pulse,s,z,.094*v,p,.41)
    add(pulse,s+.375,z,.025*v,-p,.29)
for start,count,notes in [(4,8,[55,62,67,58]),(6,6,[58,65,70,62]),(7.5,6,[57,64,69,61]),
                          (9,8,[62,69,74,65]),(11,4,[60,69,72,65]),(12,4,[58,65,70,62]),
                          (13,4,[57,64,69,61])]:
    for i in range(count):
        sequencer(start+.125+i*.25,notes[i%4],.25,.69 if start<9 else .53,(-1)**i*.39)
for i in range(10):
    sequencer(22+i*.25,[62,69,74,77,70,65,74,77,73,76][i],.212,.8,(-1)**i*.49)

# 0: The black veil. D–A–F–E is the four-note signal.
nebula(0,4.73,38,1.13)
low(0,26,3.88,.75)
chord(.03,[38,45,50],3.82,.83,'horn')
chord(.38,[53,57,64,69],3.47,.56)
chord(1.24,[62,69],2.54,.64,'voice')
bell(.04,74,.95,-.14)
bell(1.48,81,.76,.31)
bell(2.54,77,.63,-.21)
bell(3.11,76,.56,.26)
drum(.003,1.14)
drum(.72,.46,1)
line(.47,[(50,1.01),(57,.98),(53,.56),(52,.64)],.83)
swell(2.43,1.53,.64)

# 4: Tactical marks and two wings in contrary motion.
for s,d,n,c in [(4,2,31,gm),(6,1.5,34,bb),(7.5,1.5,33,A)]:
    breathe(s,d,n,c,.66)
    drum(s,.69)
    drum(s+.742,.57,1)
    drum(s+1.01,.58,2)
for i,n in enumerate([58,62,65,69,70,69,67,65,65,62,58,57,58,61,64,69]):
    play(4.5+i*.25,n,.21,.59,'spic',-.5)
    if i%4==1:bell(4.5+i*.25,n+12,.48,.24)
chord(5.64,[43,50],.36,.53,'horn')
chord(6.03,[46,53],1.15,.71,'horn')
chord(7.5,[45,52],1.33,.73,'horn')
swell(7.42,1.55,.91)
for i in range(7): sn(8+i*.125,.19+.059*i)

# 9: The human hull assembles, a single horn phrase emerges.
hit(9)
for s,d,n,c in [(9,2,26,dm),(11,1,36,F),(12,1,34,bb),(13,1,33,A)]:
    breathe(s,d,n,c,.85)
    chord(s,[c[0]+12,c[1]+12],d,.71,'voice')
line(9,[(62,.71),(65,.29),(69,.82),(67,.18),(65,.58),(60,.42),(62,.65),(65,.35),(64,.9)],1.23,True)
military(9.5,4.31,.63)
bell(10,81,.76,.32)
bell(12,86,.57,-.3)
swell(12.61,1.31,.67)

# 14: Alien alloy. Root pedal under a falling semitone and stretched metal partials.
hit(14,.97)
gong(14,39,1.14)
gong(16.03,34,.88)
nebula(14,4.22,38,1.12)
low(14,26,2.93,.92)
low(17,33,.94,.91)
line(14,[(51,.79),(50,.59),(46,.54),(51,.78),(50,.25),(49,.91)],1.17)
chord(14,[39,46,55],1.09,.86,'horn')
chord(15.15,[38,45,53],.73,.82,'horn')
chord(16,[39,46,55],.76,.88,'horn')
chord(17,[33,45,52],.93,.97,'horn')
chord(14.16,[67,70,75],1.55,.62,'voice')
chord(15.99,[63,67,70],.82,.79,'voice')
chord(17,[61,64,70],.89,.85,'voice')
for s in [15.34,15.58,16,16.74,17,17.48,17.73]:drum(s,.69,1 if s%1 else 0)
swell(16.19,1.8,.89)

# 18: Assembly lines. More voices on each pass, ending with a hard breath at 24.6.
hit(18,.97)
for i,(n,c) in enumerate([(26,dm),(29,F),(34,bb),(33,A),(26,dm),(34,bb)]):
    breathe(18+i,1,n,c,.81+.042*i,i>=2)
    chord(18+i,[c[0],c[1]],.37,.86,'horn')
    chord(18.51+i,[c[2]+12,c[3]+12],.42,.74,'voice')
line(18,[(50,.75),(57,.25),(60,.79),(57,.21),(62,.67),(65,.33),(64,1),
         (65,.51),(69,.49),(70,.49),(74,.5),(73,.51)],1.06,True)
military(18,4,.8,True)
breathe(24,.56,33,A,1.03,True)
swell(21.56,3.06,1.15)
for i in range(5):
    drum(22+i*.5,.82)
    drum(22.28+i*.5,.69,1)
for i in range(16):sn(22+i*.125,.24+i*.022)
for i in range(9):sn(24+i*.0625,.51+.043*i)
chord(23.01,[58,62,65],.88,.83,'voice')
chord(24,[57,61,64],.59,.92,'voice')

# 25: The full theme. Brass in unison with the violins one octave up.
hit(25,1.3)
nebula(25,4.12,38,.69)
for s,d,n,c in [(25,1.5,26,dm),(26.5,1,34,bb),(27.5,1,31,gm),(28.5,.5,33,A)]:
    breathe(s,d,n,c,1.1,True)
    chord(s,[c[0],c[1]],.41,1.08,'horn')
    chord(s,[c[2]+12,c[3]+12],d,.87,'voice')
line(25,[(62,.72),(65,.28),(69,.5),(70,.69),(69,.31),(67,.56),(62,.44),(64,.48)],1.46,True)
military(25,4,.92,True)
swell(28.03,.95,.79)
# 29: Golden line of fire. Inverted enemy motif, choir over a pedal.
gong(29,39,.87)
crash(29,.93)
for s,d,n,c in [(29,1,27,eb),(30,1,26,dm),(31,.75,34,bb),(31.75,.75,33,A)]:
    breathe(s,d,n,c,.93,True)
    chord(s,[c[0],c[1]],d*.74,.91,'horn')
line(29,[(63,.63),(62,.37),(57,.69),(53,.31),(58,.53),(62,.22),(61,.72)],1.27,True)
military(29,3.5,.8)
for i in range(7):sn(31.6+i*.125,.31+.06*i)
swell(31.25,1.23,.79)
# 32.5: Crossing the line, development and ascending sequence.
crash(32.5,.87)
for s,d,n,c in [(32.5,1,26,dm),(33.5,1,29,F),(34.5,1,31,gm),(35.5,1,33,A)]:
    breathe(s,d,n,c,1,True)
    chord(s,[c[0],c[1]],.39,.96,'horn')
    chord(s+.527,[c[0],c[1]],.21,.72,'horn')
line(32.5,[(62,.41),(57,.34),(62,.25),(65,.48),(60,.26),(65,.26),
           (67,.48),(62,.26),(67,.26),(69,.52),(73,.44)],1.32,True)
military(32.5,4,.87,True)
swell(35.12,1.34,.86)
# 36.5: Both wings converge in contrary motion.
crash(36.5,1.12)
for s,d,n,c in [(36.5,1,26,dm),(37.5,1,34,bb),(38.5,.75,36,C),(39.25,.75,33,A)]:
    breathe(s,d,n,c,1.14,True)
    chord(s,[c[2]+12,c[3]+12],d,1.04,'voice')
    chord(s,[c[0],c[1]],d*.67,.84,'horn')
line(36.5,[(74,.74),(69,.26),(70,.5),(65,.5),(67,.5),(72,.25),(73,.68)],1.32,True)
for i,n in enumerate([50,53,57,62,58,62,65,70,60,64,67,61,64,69]):
    play(36.5+.25*i,n,.23,.91,'spic',.39)
military(36.5,3.5,.96,True)
swell(38.47,1.52,1.03)
# 40: The battered flagship. Leave room for the expansion front.
hit(40,1.03)
low(40,26,.71,.92)
chord(40,[38,45,50,57],.69,1.03,'horn')
chord(40,[65,69,74],.91,.85,'voice')
chord(40.8,[34,41,46,53],.59,.78,'horn')
chord(41.45,[33,45,52,61],.65,.84,'horn')
for s in [40.806,41.46]:drum(s,.78,1)
swell(41.45,.76,.72)
# 42.3: Picardy third. Resolve the four-note signal in major, then open fifths.
crash(42.3,.73)
low(42.31,26,2.91,.65)
nebula(42.32,3.56,38,.74)
chord(42.31,[38,45,50,54],2.69,.74,'horn')
chord(42.33,[57,62,66,69],3.06,.88,'voice')
chord(42.43,[50,57,62,69],2.9,.58)
line(42.66,[(62,.46),(69,.65),(66,.53),(64,.29),(62,.98)],.94)
for s,n in [(42.35,74),(43.13,81),(43.8,78),(44.28,76),(44.64,74)]:bell(s,n,.83,-.18)
print('Orchestra synthesized.',flush=True)

# Synthetic concert hall with early reflections, diffuse tails and HF absorption.
def room(bus):
    wet=new()
    t=time(2.85)
    for j in (0,1):
        ir=noise(t,170,4600)*exp(-t/.406)+noise(t,1500,9400)*exp(-t/.188)*.54
        ir*=np.clip((t-.034)/.024,0,1)
        ir/=np.linalg.norm(ir)
        ir*=.74
        for k,g in [(13,.34),(29,-.24),(42,.18),(67,-.13),(94,.09)]:
            ir[round(sr*(k+rand(0,9))/1000)]+=g
        wet[j]=sig.oaconvolve(.77*bus[j]+.23*bus[1-j],ir)[:N]
    return wet
def meter(x):
    info=subprocess.run(['ffmpeg','-nostdin','-f','f32le','-ar',str(sr),'-ac','2','-i','pipe:0',
                         '-af','ebur128=peak=true','-f','null','-'],
             input=x.T.astype('<f4').tobytes(),capture_output=True,check=True).stderr.decode().split('Summary:')[-1]
    return [float(re.search(key+r':\s*([-0-9.]+)',info).group(1)) for key in ['I','LRA','Peak']]
def gain(x):return 10**(x/20)
def rms_filter(x,length):
    return np.sqrt(np.maximum(1e-10,ndimage.uniform_filter1d((x**2).mean(0),round(sr*length))))
def db(x):return 20*np.log10(x+1e-10)
def diag(label,x):
    print(label,'LUFS/LRA/dBTP',meter(x),flush=True)
    print('RMS per second',np.round(db(np.sqrt((x.reshape(2,46,sr)**2).mean((0,2))))).astype(int))
    print('Correlation',np.round(np.corrcoef(x)[0,1],3))
# Tone shaping, and linked compression to preserve stereo cues.
import battlefx
battle=battlefx.render(sr)
t=time(46)
gap=np.interp(t,[0,.002,24.574,24.668,24.943,24.997,45.65,45.985],[0,1,1,.018,.018,1,1,0])
front=filt(fx,26,13700)*gap
front/=np.maximum(1,rms_filter(front,.12)/.152)**.48
effects=front*.96+battle
ensemble=filt(strings,74,10800)+filt(horns,49,8200)
ensemble+=filt(pulse,25,11000)+filt(drums,37,15000)+1.04*room(hall)
ensemble=filt(ensemble,25,16500)
# Widen high desks slightly, keeping low brass anchored for mono playback.
side=filt(ensemble[0]-ensemble[1],245,12000)*.085
ensemble+=np.stack([side,-side])
ensemble/=np.maximum(1,rms_filter(ensemble,.132)/.175)**.53
ensemble*=gap
ensemble*=gain(-16.1-meter(ensemble)[0])
# Give each main gun, collision and wave a little room in the orchestra.
intensity=np.clip((rms_filter(effects,.142)-.075)/.133,0,1)
ensemble*=1-.21*intensity
ensemble*=np.interp(t,[0,4,6,9,22,24.6,25,29,36.5,40,40.5,42.1,42.3,43.5,45.7],
                      [1.03,.96,.96,1,1,1,1.06,1.03,1.08,1.05,.94,.77,.83,1.02,.94])
diag('Raw music',ensemble)
diag('Raw sfx',effects)
def master(m,s):
    # Common gain for the stems so their samples sum to the print master.
    z=m+s
    g=gain(-13.7-meter(z)[0])
    for i in range(3):
        peak=np.maximum.reduce([np.max(np.abs(q),0) for q in [m,s,z]])
        peak=ndimage.maximum_filter1d(peak,round(.017*sr))
        limiter=ndimage.uniform_filter1d(.85/np.maximum(.85,peak*g),round(.012*sr))
        v=limiter*g
        loud,rng,true=meter(z*v)
        if abs(loud+13.7)<.15:break
        g*=gain(-13.7-loud)
    if true> -1.22:v*=gain(-1.22-true)
    return m*v,s*v
music,sfx=master(ensemble,effects)
diag('Mix',music+sfx)
def pcm(x):
    assert np.max(np.abs(x))<.9999
    y=np.rint(32767*x.T+(R.random((N,2))-R.random((N,2)))*(x.T!=0))
    return y.astype('<i2')
m=pcm(music)
s=pcm(sfx)
for name,x in [('music',m),('sfx',s),('score',m+s)]:
    wavfile.write(ROOT/(name+'.wav'),sr,x)
