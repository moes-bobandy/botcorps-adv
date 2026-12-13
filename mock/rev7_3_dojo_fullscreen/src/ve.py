import sys, numpy as np
from PIL import Image
d=sys.argv[1]; out=sys.argv[2]; S=int(sys.argv[3]); tags=sys.argv[4:]
ims=[Image.fromarray(np.fromfile(f"{d}/{t}_ext.rgb",np.uint8).reshape(240,320,3)).resize((320*S,240*S),Image.NEAREST) for t in tags]
cols=2 if len(ims)>1 else 1; rows=(len(ims)+cols-1)//cols
W=Image.new("RGB",(320*S*cols+8*(cols-1),240*S*rows+8*(rows-1)),(40,40,40))
for i,im in enumerate(ims): W.paste(im,((i%cols)*(320*S+8),(i//cols)*(240*S+8)))
W.save(out)
