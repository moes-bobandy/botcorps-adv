import numpy as np, sys
from PIL import Image
D=sys.argv[1]; tags=sys.argv[2].split(','); out=sys.argv[3]
W=Image.new('RGB',(len(tags)*650,480+10+270),(60,60,60))
for k,t in enumerate(tags):
    e=np.fromfile(f'{D}/{t}_ext.rgb',np.uint8).reshape(240,320,3); i=np.fromfile(f'{D}/{t}_int.rgb',np.uint8).reshape(135,240,3)
    W.paste(Image.fromarray(e).resize((640,480),Image.NEAREST),(k*650,0)); W.paste(Image.fromarray(i).resize((480,270),Image.NEAREST),(k*650,490))
W.save(out)
