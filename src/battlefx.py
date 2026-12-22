"""Procedural stereo sound effects for the orbital battle, cues in film seconds.

render() returns the isolated FX stem with shape (2, sample_count). No samples,
other files or audio device required. Change event timings in _sequence().
"""
import numpy as np
from scipy import signal, ndimage

TAU = 2*np.pi


class _Orbit:
    def __init__(self, sr):
        self.sr = sr
        self.rng = np.random.default_rng(423071)
        self.offset = round(sr * 25)
        self.bed = np.zeros((2, 46*sr-self.offset), np.float64)

    def grid(self, duration):
        return np.arange(round(duration*self.sr))/self.sr

    def noise(self, t, lo, hi):
        sos = signal.butter(2, (lo, hi), fs=self.sr, btype='bandpass', output='sos')
        x = signal.sosfilt(sos, self.rng.normal(size=t.size))
        return x / (1e-8+x.std())

    def phase(self, hz):
        return np.cumsum(hz) * (TAU/self.sr)

    @staticmethod
    def gate(t, attack=.001, release=.025):
        return np.minimum(1,t/attack)*np.minimum(1,(t[-1]-t)/release)

    def emit(self, when, x, pan=0., gain=1.):
        # Equal-power trajectory. Keep sub-bass closer to centre at source.
        i = round(when*self.sr)-self.offset
        j = min(self.bed.shape[1], i+len(x))
        if i>=j or j<=0:
            return
        cut = slice(max(0,-i), j-i)
        p = np.clip(pan,-.98,.98)
        y = x*gain
        self.bed[0,max(i,0):j] += (y*np.sqrt(1-p))[cut]
        self.bed[1,max(i,0):j] += (y*np.sqrt(1+p))[cut]

    def fly(self, center, direction, v=1., rate=1., tone=103., span=.9):
        """Passing turbofan. Radial speed changes fastest at closest approach."""
        t = self.grid(1.67/rate)
        u = t*rate-.69
        dist = np.hypot(u,.087)
        speed = u/dist
        pan = span*direction*speed
        when = center-.69/rate
        envelope = self.gate(t,.19/rate,.32/rate)*(.087/dist)**1.32
        freq = tone*(1-.51*speed)*(1+.007*np.sin(TAU*t*7))
        phase = self.phase(freq)
        blade = np.sin(phase*2+.72*np.sin(phase*3))
        blade += .32*np.sin(phase*4.02)+.19*np.sin(phase*8.07)
        body = .83*np.sin(phase)+.32*blade
        body += .14*np.sin(phase*8.76+.28*np.sin(phase*.47))
        # Advect the exhaust texture at the same Doppler ratio as the rotor.
        pos = np.cumsum(freq/tone)
        n = self.noise(t,96,940)+.39*self.noise(t,850,5000)
        buffeting = np.interp(pos,np.arange(len(t)),n)
        mantle = 1+.18*np.sin(phase*.34)+.12*np.cos(phase*.19)
        jet = .66*body+.58*buffeting*mantle
        self.emit(when, np.tanh(jet)*envelope, pan, v*.42)
        # Delayed, wider thrust wash as the vehicle recedes.
        for side in (-1,1):
            wash = self.noise(t,50,380)+.26*self.noise(t,450,2700)
            h = self.gate(t,.1,.19)*(.17/np.hypot(.17,u-.093))**1.58
            self.emit(when,wash*h,.51*pan+.41*side,v*.092)

    def concussion(self, s, f, v, p=0., d=.41):
        t=self.grid(d*4.7)
        a=self.phase(f*(1+1.15*np.exp(-t/.031)+.48*np.exp(-t/.162)))
        x=np.sin(a)+.34*np.sin(a*2.026)+.127*np.sin(a*3.14)
        self.emit(s,x*np.exp(-t/d)*self.gate(t,.002,.08),p*.27,v)

    def bolt(self,s,p,end,v=1.,gold=False):
        """Blue needle shots and amber, heavier counter-battery fire."""
        k=self.rng.uniform(.94,1.073)*(.68 if gold else 1.)
        t=self.grid(.52/k)
        u=t*k
        a=self.phase(k*(178+1010*np.exp(-u/.055)+1590*np.exp(-u/.0093)))
        path=p+(end-p)*(1-np.exp(-u/.094))
        if gold:
            plasma=np.sin(.48*a+1.66*np.sin(a*.76))+.45*np.sin(a*.98)
            plasma+=.54*self.noise(t,165,1690)
        else:
            plasma=np.sin(a+.46*np.sin(a*1.47))+.24*np.sin(a*2.08)
            plasma+=.37*self.noise(t,650,4670)
        crack=self.noise(t,430,5500)*np.exp(-u/.013)
        jet=self.noise(t,90,540)*np.exp(-u/.091)
        self.emit(s,(.166*plasma*np.exp(-u/.109)+.136*crack+.133*jet)*self.gate(t,.0004),
                  path,v)
        self.concussion(s,82*k,v*.17,p,.044/k)
        self.emit(s+.087,plasma*np.exp(-u/.12)*self.gate(t,.002),-.68*path,v*.031)

    def charge(self,s,d,v,p=0.):
        t=self.grid(d)
        u=t/d
        a=self.phase(95*2**(2.3*u**2))
        val=np.sin(a+.55*np.sin(a*1.93))+.46*np.sin(a*2.019)
        w=.55+.45*np.sin(TAU*(6*t+13*u*u))**2
        swell=self.gate(t,.09,.009)*u**1.7
        self.emit(s,(val*w+.39*self.noise(t,570,3870))*swell,p,v*.164)
        self.emit(s,np.sin(a*.49)*swell,-p,v*.11)

    def lance(self,s,v=1.):
        """The flagship's main weapon, a sustained rough-edged arc."""
        self.charge(s-.69,.683,.99,.29)
        self.concussion(s,38,.48*v,.15,.362)
        t=self.grid(1.56)
        a=self.phase(64+213*np.exp(-t/.132)+248*np.exp(-t/.009)+5*np.sin(43*t))
        teeth=np.sin(a*2+1.74*np.sin(a*1.51))+.65*np.sin(a*3.014)
        teeth+=.34*np.sin(a*5.933)+.24*np.sin(a*8.141)
        x=np.tanh(teeth*1.38+.32*self.noise(t,410,2300))
        envelope=np.exp(-t/.584)*(.89+.11*np.sin(111*t))*self.gate(t,.001,.175)
        path=.56-.94*np.tanh(3*t)
        self.emit(s,x*envelope,path,v*.253)
        for k in [-1,1]:
            f=self.noise(t,128,1430)+.45*self.noise(t,2500,6150)
            self.emit(s,f*envelope,(path+k)*.49,v*.098)
        self.emit(s,self.noise(t,285,7590)*np.exp(-t/.027)*self.gate(t,.0004),.1,v*.21)

    def boom(self,s,v=1.,p=0.,size=1.,shards=6):
        """Crack, expanding pressure front, boiling debris, and aftershock."""
        t=self.grid(2.07*size)
        u=t/size
        self.concussion(s+.009,42/size**.56,.46*v,p,.315*size)
        self.concussion(s+.132*size,59/size**.53,.146*v,-p,.224*size)
        z=self.noise(t,90,2400)+.44*self.noise(t,3000,8200)
        self.emit(s,z*self.gate(t,.00042)*np.exp(-u/.031),p,v*.215)
        for side in (-1,1):
            r=self.rng.normal(size=round(78*size))
            w=np.interp(t,np.linspace(0,t[-1],len(r)),r)
            mod=np.clip(1+.37*w,.36,1.89)
            roll=.131*self.noise(t,42,186)*np.exp(-u/.572)
            roll+=.154*self.noise(t,156,1110)*np.exp(-u/.244)
            roll+=.062*self.noise(t,850,5500)*np.exp(-u/.122)
            roll+=.046*self.noise(t,260,1510)*np.exp(-((u-.18)/.109)**2)
            pan=.59*p+side*(.19+.44*(1-np.exp(-u/.183)))
            self.emit(s,roll*mod*self.gate(t,.006,.34),pan,v)
        for _ in range(shards):
            length=self.rng.uniform(.095,.53)
            t0=self.grid(length)
            off=0.042+self.rng.exponential(.151)*size
            k=self.rng.uniform(380,2410)
            a=self.phase(k*(.63+.46*np.exp(-t0/.092)))
            x=.64*np.sin(a+.7*np.sin(1.41*a))+.24*np.sin(a*1.826)
            x+=1.24*self.noise(t0,640,6280)*np.exp(-t0/.01)
            path=p+(self.rng.uniform(-1,1)-p)*np.minimum(1,t0/.129)
            self.emit(s+off,x*np.exp(-3.92*t0/length)*self.gate(t0,.0007),path,
                      v*self.rng.uniform(.025,.059))
        if size>1:
            # Secondary pressure wave, laterally expanding with a dark tail.
            t=self.grid(1.164*size)
            for k in [-1,1]:
                n=self.noise(t,80,620)
                peak=t/(.163*size)
                self.emit(s+.18,n*peak*np.exp(1-peak)*self.gate(t,.04,.18),
                          k*np.tanh(5*t)*.84,v*.063)

    def master(self):
        x=self.bed
        # Sparse reflections and a dark, diffuse short return.
        for i in range(2):
            t=self.grid(1.03)
            ir=self.noise(t,230,3800)*np.exp(-t/.158)
            ir[t<.034]=0
            ir*=.145/np.linalg.norm(ir)
            ir[int(self.sr*(.079+.007*i))]+=.083
            ir[int(self.sr*(.139+.013*i))]+=.042
            x[i]+=signal.oaconvolve(x[1-i],ir)[:len(x[i])]
        x=signal.sosfilt(signal.butter(3,[28,11500],fs=self.sr,btype='bandpass',output='sos'),x)
        t=self.grid(21)
        x*=self.gate(t,.024,.55)*np.clip((20.97-t)/.27,0,1)
        # Keep pauses, constrain very loud transients with a linked limiter.
        env=np.sqrt(np.maximum(1e-9,ndimage.uniform_filter1d((x*x).mean(0),round(.148*self.sr))))
        x/=np.maximum(1,env/.172)**.47
        x*=.685
        high=ndimage.maximum_filter1d(np.max(np.abs(x),0),round(.015*self.sr))
        gain=ndimage.uniform_filter1d(.98/np.maximum(.98,high),round(.009*self.sr))
        x=1.743*np.tanh(.575*x*gain)
        dst=np.zeros((2,self.sr*46),dtype=np.float32)
        dst[:,self.offset:]=x
        return dst


def _sequence(b):
    # 25.00 — split formation, leading fighters across camera.
    b.fly(25.239,1,1.08,1.02,117)
    b.fly(25.517,-1,.86,1.63,142)
    b.fly(25.781,1,.73,1.83,154)
    b.fly(26.359,-1,.98,.84,82)
    b.fly(26.912,1,.63,1.52,157)
    b.charge(27.072,.408,.59,-.34)
    # Alternating blue volley, echoes from the distant line.
    for i,s in enumerate([27.50,27.627,27.804,27.998,28.333,28.51,28.744]):
        p=(-1)**(i+1)*.74
        b.bolt(s,p,-.31*p,[1.16,.92,.82,1.03,.81,.73,.69][i])
    b.boom(28.783,.39,.39,.67,2)
    # 29.00 — heavy counter-battery and main gun.
    b.bolt(29.059,.65,-.48,.71,True)
    b.lance(29.80,1.055)
    b.bolt(30.613,-.4,.65,.69,True)
    b.bolt(30.924,.54,-.58,.76,True)
    b.fly(31.305,1,.61,1.41,96)
    b.boom(31.55,.99,-.28,1.04)
    # 32.5 — weaving between both lines.
    for s,p,g in [(32.54,-.7,False),(32.77,.73,True),(33.04,-.3,False),
                  (33.44,.71,False),(34.41,-.74,True),(34.917,.66,False),
                  (35.18,-.56,False),(35.431,.67,True)]:
        b.bolt(s,p,-p,.84,g)
    b.fly(33.158,-1,.82,1.57,122)
    b.boom(33.80,1.00,.48,.853,9)
    b.fly(34.839,1,.88,1.62,144)
    b.boom(35.80,.96,-.46,.95,8)
    # 36.50 — two wings cross, converge on the flagship.
    b.fly(36.964,1,.937,1.25,88)
    b.fly(37.235,-1,.911,1.14,123)
    b.fly(37.637,1,.66,1.58,155)
    b.fly(37.796,-1,.52,1.36,167)
    b.charge(38.03,.657,.82,-.12)
    for i,s in enumerate([38.70,38.761,38.902,38.973,39.184,39.273,39.478,39.561,39.738]):
        b.bolt(s,(-1)**i*.92,0.,1.06 if i<2 else .79)
    # 40.00 — armour peels off in stages. Leave space before final wave.
    b.boom(40.006,.54,-.13,.674,4)
    b.boom(40.80,1.02,.39,.813,8)
    b.boom(41.45,1.13,-.34,1.03,9)
    b.boom(42.30,1.42,0.,1.492,13)
    b.fly(44.139,-1,.71,.94,92)
    b.fly(44.61,-1,.45,1.21,134)
    b.fly(45.102,1,.33,.979,86)


def render(sr=48000):
    """Return a fresh stereo float32 buffer, 00:00 through 00:46."""
    battle=_Orbit(sr)
    _sequence(battle)
    return battle.master()
