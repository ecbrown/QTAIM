#!/usr/bin/env python3
"""Generates fp-twoatoms.tex and fp-closure.tex: a two-centre model density, its gradient lines and its zero-flux curve.
rho = exp(-a1 r1^2) + w exp(-a2 r2^2) (a toy density; nothing here is a molecular result)."""
import numpy as np, os
A1, A2, W = 1.1, 1.6, 0.9
C1, C2 = np.array([-1.15, 0.0]), np.array([1.15, 0.0])
def rho(p):
    return np.exp(-A1*np.sum((p-C1)**2)) + W*np.exp(-A2*np.sum((p-C2)**2))
def grad(p):
    return -2*A1*(p-C1)*np.exp(-A1*np.sum((p-C1)**2)) - 2*A2*W*(p-C2)*np.exp(-A2*np.sum((p-C2)**2))
def hess(p):
    h=1e-4; H=np.zeros((2,2))
    for i in range(2):
        e=np.zeros(2); e[i]=h
        H[:,i]=(grad(p+e)-grad(p-e))/(2*h)
    return 0.5*(H+H.T)
# saddle on the axis
f=lambda x: grad(np.array([x,0.0]))[0]
lo,hi=C1[0]+0.4,C2[0]-0.4
for _ in range(80):
    mid=0.5*(lo+hi)
    if f(lo)*f(mid)<=0: hi=mid
    else: lo=mid
xs=0.5*(lo+hi); S=np.array([xs,0.0])
w,v=np.linalg.eigh(hess(S))     # w[0]<0 (perpendicular), w[1]>0 (along axis)
perp=v[:,0]
def flow(p,sign,steps=4000,ds=0.004):
    pts=[p.copy()]
    for _ in range(steps):
        g=grad(p); n=np.linalg.norm(g)
        if n<1e-7: break
        p=p+sign*ds*g/n; pts.append(p.copy())
        if np.linalg.norm(p)>3.6: break
    return np.array(pts)
def poly(pts,step=6):
    q=pts[::step]
    return " -- ".join(f"({x:.3f},{y:.3f})" for x,y in q)
sep=[flow(S+s*1e-3*perp,-1,steps=2500) for s in (1,-1)]   # descent from the saddle along +- perp: the separatrix
bond=[flow(S+s*1e-3*np.array([1,0.0]),+1,steps=2500) for s in (1,-1)]  # ascent along the axis: bond path
# seeds for streamlines
seeds=[]
for ang in np.linspace(0,2*np.pi,22,endpoint=False):
    seeds.append(C1+0.35*np.array([np.cos(ang),np.sin(ang)]))
for ang in np.linspace(0,2*np.pi,18,endpoint=False):
    seeds.append(C2+0.35*np.array([np.cos(ang),np.sin(ang)]))
streams=[flow(p,-1,steps=1100,ds=0.008) for p in seeds]  # descend away from the maxima
def contour(level):
    # trace one closed contour per centre by marching rays
    out=[]
    for C in (C1,C2):
        pts=[]
        for ang in np.linspace(0,2*np.pi,90):
            d=np.array([np.cos(ang),np.sin(ang)]); lo,hi=0.0,3.0
            if rho(C+hi*d)>level: pts=None; break
            for _ in range(50):
                mid=0.5*(lo+hi)
                if rho(C+mid*d)>level: lo=mid
                else: hi=mid
            pts.append(C+0.5*(lo+hi)*d)
        if pts is not None: out.append(np.array(pts))
    return out
HEAD=r"""\documentclass[tikz,border=2pt]{standalone}
\input{preamble}
\usetikzlibrary{arrows.meta,decorations.markings}
\definecolor{ink}{HTML}{18202A}\definecolor{mut}{HTML}{56626E}\definecolor{blu}{HTML}{2459A6}\definecolor{teal}{HTML}{0D7A83}
\definecolor{red}{HTML}{B8342A}\definecolor{amb}{HTML}{B3680D}\definecolor{pur}{HTML}{6A3FB0}\definecolor{grid}{HTML}{B8C2CC}
\definecolor{fillA}{HTML}{E4DCF5}\definecolor{fillB}{HTML}{DCEBEF}
\begin{document}
"""
def arrow_mid(pts,col,lw="0.9bp",at=0.5):
    k=int(len(pts)*at); k=max(1,min(len(pts)-2,k))
    a=pts[k-1]; b=pts[k]
    return f"\\draw[{col},line width={lw},-{{Stealth[length=4.5bp]}}] ({a[0]:.3f},{a[1]:.3f}) -- ({b[0]:.3f},{b[1]:.3f});\n"
# ---- figure 1: gradient lines, basins, bond path
t=HEAD+r"\begin{tikzpicture}[scale=1.55,font=\fontsize{10bp}{12bp}\selectfont,text=ink,line cap=round,line join=round]"+"\n"
# basin fills: left of the separatrix and right of it
sepL=np.vstack([sep[0][::-1],sep[1][1:]])   # curve through the saddle
ys=sepL[:,1]; 
t+="\\clip (-3.3,-2.45) rectangle (3.3,2.45);\n"
left=[(-3.3,ys.min()-1)]+[(x,y) for x,y in sepL[::8]]+[(-3.3,ys.max()+1)]
t+="\\fill[fillA] (-3.3,-2.45) -- "+" -- ".join(f"({x:.3f},{y:.3f})" for x,y in sepL[::8][np.argsort(sepL[::8][:,1])])+" -- (-3.3,2.45) -- cycle;\n"
t+="\\fill[fillB] (3.3,-2.45) -- "+" -- ".join(f"({x:.3f},{y:.3f})" for x,y in sepL[::8][np.argsort(sepL[::8][:,1])])+" -- (3.3,2.45) -- cycle;\n"
for lvl in (0.6,0.35,0.18,0.08):
    for c in contour(lvl):
        t+="\\draw[grid,line width=0.5bp] "+" -- ".join(f"({x:.3f},{y:.3f})" for x,y in c)+" -- cycle;\n"
for s in streams:
    if len(s)>20:
        t+=f"\\draw[blu!70,line width=0.55bp] {poly(s,10)};\n"
        t+=arrow_mid(s[::1],"blu!70","0.55bp",0.45)
for b in sep:
    t+=f"\\draw[red,line width=1.5bp] {poly(b,6)};\n"
for b in bond:
    t+=f"\\draw[teal,line width=1.5bp] {poly(b,6)};\n"
t+=f"\\fill[amb] ({S[0]:.3f},0) circle (2.6bp);\n"
for C,l in ((C1,"A"),(C2,"B")):
    t+=f"\\fill[pur] ({C[0]:.3f},0) circle (3bp);\n"
t+=f"\\node[pur,font=\\fontsize{{12bp}}{{12bp}}\\selectfont] at ({C1[0]-0.5:.3f},0.8) {{$\\Omega_A$}};\n"
t+=f"\\node[teal!60!black,font=\\fontsize{{12bp}}{{12bp}}\\selectfont] at ({C2[0]+0.55:.3f},0.8) {{$\\Omega_B$}};\n"
t+=f"\\node[amb,anchor=north west] at ({S[0]-0.05:.3f},-0.55) {{bond critical point}};\n\\draw[amb,line width=0.6bp] ({S[0]:.3f},-0.08) -- ({S[0]+0.05:.3f},-0.52);\n"
t+=f"\\node[red,anchor=west] at ({S[0]+0.12:.3f},1.55) {{$\\nabla\\rho\\cdot\\mathbf n=0$}};\n"
t+=f"\\node[teal!60!black,anchor=north] at ({0.3*(C1[0]+S[0]):.3f},-0.18) {{bond path}};\n"
t+=f"\\node[blu,anchor=south west] at (-3.25,-2.4) {{gradient lines of $\\rho$ (ascent)}};\n"
t+="\\end{tikzpicture}\n\\end{document}\n"
open("fp-twoatoms.tex","w").write(t)
# ---- figure 2: a region that is not closed against the zero-flux region
t=HEAD+r"\begin{tikzpicture}[scale=1.45,font=\fontsize{10bp}{12bp}\selectfont,text=ink,line cap=round,line join=round]"+"\n"
t+="\\begin{scope}\n\\clip (-3.3,-2.2) rectangle (3.3,2.2);\n"
for lvl in (0.6,0.35,0.18,0.08):
    for c in contour(lvl):
        t+="\\draw[grid,line width=0.5bp] "+" -- ".join(f"({x:.3f},{y:.3f})" for x,y in c)+" -- cycle;\n"
# region 1: a disc around A, arrows of grad rho on its boundary, drawn with length proportional to the normal component
R=1.15
t+=f"\\draw[pur,line width=1.2bp] ({C1[0]:.3f},0) circle ({R});\n"
net=0.0
for ang in np.linspace(0,2*np.pi,16,endpoint=False):
    n=np.array([np.cos(ang),np.sin(ang)]); p=C1+R*n; g=grad(p); gn=g@n
    sc=0.55
    q=p+sc*g/np.linalg.norm(g)*min(1.0,np.linalg.norm(g)*2.2)
    col="red" if gn>0 else "blu"
    t+=f"\\draw[{col},line width=0.8bp,-{{Stealth[length=4bp]}}] ({p[0]:.3f},{p[1]:.3f}) -- ({q[0]:.3f},{q[1]:.3f});\n"
# region 2: zero-flux basin boundary of A with tangent arrows
for b in sep:
    t+=f"\\draw[teal,line width=0.9bp] {poly(b,6)};\n"
for yv in (-1.6,-1.0,-0.45,0.45,1.0,1.6):
    # point on separatrix nearest to that height
    j=np.argmin(np.abs(sepL[:,1]-yv)); p=sepL[j]; g=grad(p); g=g/np.linalg.norm(g)
    q=p+0.5*g
    t+=f"\\draw[teal!70!black,line width=0.8bp,-{{Stealth[length=6.5bp]}}] ({p[0]:.3f},{p[1]:.3f}) -- ({q[0]:.3f},{q[1]:.3f});\n"
for C in (C1,C2):
    t+=f"\\fill[pur] ({C[0]:.3f},0) circle (3bp);\n"
t+=f"\\node[pur,anchor=south] at ({C1[0]:.3f},{R+0.05:.3f}) {{disc: $\\nabla\\rho\\cdot\\mathbf n\\neq0$}};\n"
t+=f"\\node[teal!60!black,anchor=south west] at ({S[0]+0.12:.3f},1.7) {{basin edge: $\\nabla\\rho\\cdot\\mathbf n=0$}};\n"
t+="\\end{scope}\n\\end{tikzpicture}\n\\end{document}\n"
open("fp-closure.tex","w").write(t)
print("saddle",S,"hess eig",w)
