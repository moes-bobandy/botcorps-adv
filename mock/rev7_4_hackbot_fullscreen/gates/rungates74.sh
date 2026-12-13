cd /tmp/r74/g74
G=/tmp/r67/tree73/tools/adv_land68/gate68.py; R=/tmp/r67/out_after68b
for m in compose live; do python3 $G ./gate66 $R h68_${m}_0 $m 0 0,1,2,3,4,5,6 > home_${m}_s00.log 2>&1; python3 $G ./gate66 $R h68_${m}_2738 $m 27,38 3 > home_${m}_s27_38_p3.log 2>&1; done
python3 /tmp/r67/mg71/ab_home.py ./gate66 /tmp/r67/g73/gate66_70 ab_out > ab_home.log 2>&1
python3 /tmp/r67/tree73/tools/adv_land66/gate_g2_regress.py ./g2mock /tmp/mock/mock out_g2 /tmp/r67/wt/mock/rev6_9c_g2_textart_corner/frames > g2.log 2>&1
rm -rf om; L66_MG_PHASE=600 python3 /tmp/r67/mg71/run71.py ./gate66 om > om.log 2>&1
rm -rf ls74 && mkdir -p ls74 && cp logmock70h /tmp/r67/ls70h/render70h.py ls74/ && ln -sfn /tmp/r67/ls70f ls70f && ln -sfn /tmp/r67/ls70g ls70g && cd ls74 && ln -sfn ../ls70f ls70f && ln -sfn ../ls70g ls70g && python3 render70h.py > render.out 2>&1
cd /tmp/r74/g74
# Dojo rev7.3b (48) and scan tower rev7.2d (84): rebuilt harnesses (byte-identical to the locked ones) re-rendered
python3 /tmp/r73/run73.py /tmp/r74/g/rm6 /tmp/r74/g74/dojo > dojo.log 2>&1
python3 /tmp/r67/d72/run72d.py /tmp/r74/g/rm5 /tmp/r74/g74/scan > scan.log 2>&1
echo GATES_DONE > gates.done
