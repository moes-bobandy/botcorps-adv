#!/usr/bin/env python3
"""Pixel-diff two 240x320 RGB888 frames. Banner bbox is LV_R_TICK {1,1,238,23} inclusive."""
import sys
from pathlib import Path
W,H=240,320
X0,Y0,X1,Y1=1,1,238,23

def load(p):
    b=Path(p).read_bytes()
    assert len(b)==W*H*3, (p,len(b))
    return b

def main(a,b):
    A,B=load(a),load(b)
    out=inside=0
    for y in range(H):
        for x in range(W):
            i=(y*W+x)*3
            if A[i:i+3]!=B[i:i+3]:
                if X0<=x<=X1 and Y0<=y<=Y1: inside+=1
                else: out+=1
    print(f"outside_banner={out} inside_banner={inside}")
    return 0 if out==0 else 1

if __name__=="__main__":
    sys.exit(main(sys.argv[1], sys.argv[2]))
