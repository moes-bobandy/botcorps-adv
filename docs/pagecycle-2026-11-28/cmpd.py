import glob,os,sys
P='/tmp/pc'; A,B=sys.argv[1],sys.argv[2]
for f in sorted(glob.glob(f'{P}/{A}/*.rgb')):
    n=os.path.basename(f); a=open(f,'rb').read(); b=open(f'{P}/{B}/{n}','rb').read()
    FS=240*320*3; nf=len(a)//FS; d=[]
    for i in range(nf):
        fa=a[i*FS:(i+1)*FS]; fb=b[i*FS:(i+1)*FS]
        if fa!=fb: d.append((i,sum(1 for j in range(0,FS,3) if fa[j:j+3]!=fb[j:j+3])))
    print(n,len(a)==len(b),nf,'diff frames:',d)
