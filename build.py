import base64,gzip,subprocess,os
R=os.path.dirname(os.path.abspath(__file__));W=R+'/web/'
fonts=[('Orb','700','orbitron-latin-700-normal'),('Raj','500','rajdhani-latin-500-normal'),('Raj','700','rajdhani-latin-700-normal')]
fcss=''.join("@font-face{font-family:%s;font-weight:%s;font-display:swap;src:url(data:font/woff2;base64,%s) format('woff2')}"%(n,w,base64.b64encode(open(W+'fonts/'+f+'.woff2','rb').read()).decode()) for n,w,f in fonts)
h=open(W+'radar_src.html').read()
for k,f in [('CSS','dark.css'),('LIQUID','liquid.js'),('MATA','mata.js'),('VIDEO','video.js'),('FITUR','fitur.js'),('STUDIO','studio.js'),('MUSIK','musik.js'),('DEMO','demo.js')]:h=h.replace('/*%s*/'%k,open(W+f).read())
h=h.replace('/*FONTS*/',fcss)
open('/tmp/rf_full.html','w').write(h)
subprocess.run(['node',R+'/mini.js','/tmp/rf_full.html','/tmp/rf_min.html'],check=True,cwd=R)
h=open('/tmp/rf_min.html').read()
open(R+'/docs/index.html','w').write(h)
gz=gzip.compress(h.encode(),9)
out=['#pragma once','#include <Arduino.h>','const size_t HALAMAN_GZ_LEN = %d;'%len(gz),'const uint8_t HALAMAN_GZ[] PROGMEM = {']
out+=['  '+','.join('0x%02x'%b for b in gz[i:i+24])+',' for i in range(0,len(gz),24)]+['};']
open(R+'/RadarFairuz/halaman.h','w').write('\n'.join(out)+'\n')
print('html',len(h),'gzip',len(gz))
