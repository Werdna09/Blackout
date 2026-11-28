"""Original articulated costume studies. Run with Python + Pillow to rebuild atlas.png.

Each row contains rest, eight phases of gait and recoil, feet registered
at the same point. Eight compass bearings per costume. Coordinates are metres
in the actor's forward, lateral and vertical axes. Nothing here runs in-game.
"""
from math import cos, sin, pi, sqrt
from pathlib import Path
from PIL import Image, ImageDraw, ImageFilter

TILE, UNIT = 128, 56
SIZE = TILE * 2
TAU = 2*pi

def pose(costume, bearing, frame):
    hero = costume == 0
    yaw = bearing*TAU/8
    swing = sin((frame-1)*TAU/8) if 1 <= frame <= 8 else 0
    bob = (.028 if hero else .045)*abs(swing)
    polys = []

    def camera(p):
        x,y,z=p
        return (x*cos(yaw)-y*sin(yaw), x*sin(yaw)+y*cos(yaw),z)
    def facet(vertices, tone):
        p=[camera(v) for v in vertices]
        ux,uy,uz=(p[1][i]-p[0][i] for i in range(3))
        vx,vy,vz=(p[2][i]-p[0][i] for i in range(3))
        nx,ny,nz=uy*vz-uz*vy,uz*vx-ux*vz,ux*vy-uy*vx
        norm=sqrt(nx*nx+ny*ny+nz*nz)
        if not norm: return
        light=(-nx*.48+ny*.18+nz*.84)/norm
        gray=int(max(15,min(242,tone+light*27)))
        depth=sum(d+z*.75 for _,d,z in p)/len(p)
        xy=[((64+x*UNIT)*2,(113+(.75*d-z)*UNIT)*2) for x,d,z in p]
        polys.append((depth,xy,gray))

    def solid(sections,tone,sides=8):
        # Off-centre elliptical sections model clothing and joint articulation.
        rings=[[(x+a*cos((i+.5)*TAU/sides),y+b*sin((i+.5)*TAU/sides),z)
                for i in range(sides)] for x,y,z,a,b in sections]
        for low,high in zip(rings,rings[1:]):
            for i in range(sides):
                j=(i+1)%sides
                facet([low[i],low[j],high[j],high[i]],tone)
        facet(rings[-1],tone)
    def limb(a,b,r1,r2,tone):
        if a[2]>b[2]: a,b,r1,r2=b,a,r2,r1
        solid([(*a,r1,r1*.90),(*b,r2,r2*.90)],tone)

    recoil = .085 if hero and frame==9 else 0
    coat=[91,165,124][costume]; pants=[79,88,99][costume]
    lean=.045-recoil*.5 if hero else .21
    for side in [-1,1]:
        step=side*swing*(.30 if hero else .31)
        knee=(.07+step*.46,side*.105,.49+bob)
        ankle=(step-.04,side*(.14 if hero else .12),.13+max(0,-side*swing)*.08)
        limb((-.015,side*.10,.90+bob),knee,.122,.088,pants)
        limb(knee,ankle,.092,.065,pants-8)
        x,y,z=ankle
        solid([(x+.055,y,z-.115,.151,.073),(x+.05,y,z-.06,.15,.079),
               (x-.004,y,z+.075,.076,.074)],47)
    hem=.66 if hero else .84
    solid([(-.065,0,hem+bob,.22,.255),(-.02,0,.92+bob,.158,.195),
           (.005,0,1.07+bob,.155,.187),(lean,0,1.37+bob,.145,.235),
           (lean,0,1.46+bob,.095,.14)],coat)
    # Collar and offset neck emerge from the sloped shoulders.
    solid([(lean,0,1.37+bob,.136,.15),(lean+.025,0,1.48+bob,.12,.12)],coat-17)
    head=lean+(.05 if hero else .12)
    chin=(1.51 if hero else 1.43)+bob
    solid([(head+.034,0,chin,.075,.078),(head+.014,0,chin+.10,.116,.100),
           (head-.008,0,chin+.19,.115,.101)],180)
    solid([(head-.02,0,chin+.125,.119,.104),(head-.018,0,chin+.22,.117,.105),
           (head-.029,0,chin+.265,.075,.077)],42 if hero else 86)
    solid([(head+.117,0,chin+.083,.032,.024),(head+.10,0,chin+.142,.022,.026)],172)
    if hero:
        solid([(-.22,0,.98+bob,.109,.142),(-.232,0,1.07+bob,.14,.164),
               (-.20,0,1.39+bob,.135,.154),(-.166,0,1.44+bob,.10,.123)],107)
        solid([(-.324,0,1.038+bob,.059,.119),(-.327,0,1.18+bob,.06,.122)],84)
        for side in [-1,1]:
            limb((.13,side*.13,1.08+bob),(.115,side*.167,1.43+bob),.022,.032,55)
    for side in [-1,1]:
        shoulder=(lean,side*.19,1.37+bob)
        if hero:
            elbow=(.235,side*.185,1.19+bob)
            wrist=(.52-recoil,side*.040,1.33+bob+recoil)
        else:
            drag=swing*side*.11
            elbow=(.17+drag,side*.244,1.09+bob)
            wrist=(.36+drag,side*.22,1.00+bob+side*.09)
        limb(shoulder,elbow,.096,.071,coat)
        limb(elbow,wrist,.076,.047,coat-7)
        x,y,z=wrist
        solid([(x+.025,y,z-.042,.054,.048),(x+.043,y,z+.048,.065,.047)],176)
    if hero:
        bob += recoil
        # grip, slide, muzzle. Distinct metal top edge at play scale.
        solid([(.56-recoil,0,1.24+bob,.045,.031),(.61-recoil,0,1.38+bob,.05,.035)],46,4)
        facet([(.55-recoil,-.033,1.345+bob),(.83-recoil,-.033,1.345+bob),
               (.83-recoil,-.033,1.405+bob),(.55-recoil,-.033,1.405+bob)],100)
        facet([(.55-recoil,.033,1.345+bob),(.83-recoil,.033,1.345+bob),
               (.83-recoil,.033,1.405+bob),(.55-recoil,.033,1.405+bob)],100)
        facet([(.55-recoil,-.033,1.405+bob),(.83-recoil,-.033,1.405+bob),
               (.83-recoil,.033,1.405+bob),(.55-recoil,.033,1.405+bob)],182)

    canvas=Image.new('RGBA',(SIZE,SIZE))
    draw=ImageDraw.Draw(canvas)
    for _,xy,gray in sorted(polys,key=lambda p:p[0]):
        draw.polygon(xy,fill=(gray,gray,gray,255))
    # Thin graphite/silver silhouette separates the costume from asphalt.
    rim = Image.new('RGBA',canvas.size,(164,162,161,0))
    rim.putalpha(canvas.getchannel('A').filter(ImageFilter.MaxFilter(3)))
    rim.alpha_composite(canvas)
    return rim.resize((TILE,TILE),Image.Resampling.LANCZOS)

if __name__ == '__main__':
    atlas=Image.new('RGBA',(10*TILE,24*TILE))
    for costume in range(3):
        for bearing in range(8):
            for frame in range(10):
                atlas.paste(pose(costume,bearing,frame),(frame*TILE,(8*costume+bearing)*TILE))
    atlas.save(Path(__file__).with_name('atlas.png'),optimize=True)
