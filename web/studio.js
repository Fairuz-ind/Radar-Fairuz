const STUDIO=(()=>{
 const NM=['C','C#','D','D#','E','F','F#','G','G#','A','A#','B'],SOL=['do','di','re','ri','mi','fa','fi','sol','sel','la','li','si'];
 const ANG={0:'1',2:'2',4:'3',5:'4',7:'5',9:'6',11:'7'};
 const frek=m=>Math.round(440*Math.pow(2,(m-69)/12));
 let lagu=[],dur=1,ac=null,mainT=[];
 try{lagu=JSON.parse(localStorage.getItem('rf_lagu')||'[]');$('sJudul').value=localStorage.getItem('rf_laguj')||'Lagu buatanku'}catch(e){}
 const simpan=()=>{try{localStorage.setItem('rf_lagu',JSON.stringify(lagu));localStorage.setItem('rf_laguj',$('sJudul').value)}catch(e){}};

 const piano=$('sPiano');const putih=[],hitam=[];for(let m=72;m<=96;m++){const k=m%12;(NM[k].length>1?hitam:putih).push(m)}
 piano.innerHTML=putih.map(m=>`<div class="w" data-m="${m}">${SOL[m%12]}</div>`).join('');
 const lw=100/putih.length;hitam.forEach(m=>{const i=putih.indexOf(m-1);const el=document.createElement('div');el.className='b';el.dataset.m=m;el.style.left=`calc(${(i+1)*lw}% - ${lw*0.3}%)`;el.style.width=lw*0.6+'%';piano.appendChild(el)});
 function bunyi(f,ms,t0){if(!ac)try{ac=new (window.AudioContext||window.webkitAudioContext)()}catch(e){return}
  const t=t0||ac.currentTime;if(f<=0)return;const o=ac.createOscillator(),g=ac.createGain();o.type='square';o.frequency.value=f;
  g.gain.setValueAtTime(.06,t);g.gain.setValueAtTime(.06,t+ms/1000*.85);g.gain.linearRampToValueAtTime(0,t+ms/1000*.9);o.connect(g).connect(ac.destination);o.start(t);o.stop(t+ms/1000)}
 function teksNot(n){if(n.m<0)return'0';const a=ANG[(n.m-72+120)%12];const ok=Math.floor((n.m-72)/12);
  return (a||'#'+ANG[(n.m-73+120)%12])+(ok>0?"'".repeat(ok):ok<0?','.repeat(-ok):'')}
 function tampil(){$('sNot').innerHTML=lagu.length?lagu.map((n,i)=>{const ok=n.m<0?0:Math.floor((n.m-72)/12),a=n.m<0?'0':(ANG[(n.m-72+120)%12]||'#'+ANG[(n.m-73+120)%12]);
   return `<span class="${n.m<0?'j':''}" data-i="${i}">${ok>0?'<sup>•</sup>':''}${a}${n.d<1?'<u>'+(n.d<=0.25?'=':'_')+'</u>':''}${ok<0?'<sub>•</sub>':''}${n.d>=2?' '+'– '.repeat(Math.round(n.d)-1):''}</span>`}).join(''):'<em>belum ada nada</em>';
  $('sInfo').textContent=`${lagu.length} nada · ±${detik().toFixed(1)} detik`;simpan()}
 const ms=d=>60000/(+$('sBpm').value)*d,detik=()=>lagu.reduce((a,n)=>a+ms(n.d),0)/1000;
 function tambah(m){if(lagu.length>=200){toast('!','Lagu penuh','maksimal 200 nada');return}lagu.push({m,d:dur});if(m>=0)bunyi(frek(m),Math.min(400,ms(dur)));tampil();$('sNot').scrollTop=9999}
 piano.addEventListener('pointerdown',e=>{const k=e.target.closest('[data-m]');if(!k)return;e.preventDefault();k.classList.add('dn');setTimeout(()=>k.classList.remove('dn'),150);tambah(+k.dataset.m);buzz(8)});
 $('sDur').onclick=e=>{const b=e.target.closest('[data-d]');if(!b)return;dur=+b.dataset.d;$('sDur').querySelectorAll('button').forEach(x=>x.classList.toggle('on',x===b))};
 $('sJeda').onclick=()=>tambah(-1);$('sHapus').onclick=()=>{lagu.pop();tampil()};

 let audio=null,panjang=20;
 $('sPanjang').onclick=e=>{const b=e.target.closest('[data-p]');if(!b)return;panjang=+b.dataset.p;$('sPanjang').querySelectorAll('button').forEach(x=>x.classList.toggle('on',x===b))};
 $('sMulai').oninput=()=>$('sMulaiV').textContent=$('sMulai').value;
 $('sFile').onchange=async e=>{const f=e.target.files[0];if(!f)return;$('sFNama').textContent='membuka '+f.name+'…';
  try{if(!ac)ac=new (window.AudioContext||window.webkitAudioContext)();audio=await ac.decodeAudioData(await f.arrayBuffer());
   $('sFNama').textContent=f.name+' · '+Math.round(audio.duration)+' detik';$('sMulai').max=Math.max(0,Math.floor(audio.duration-5));
   if(!$('sJudul').value||$('sJudul').value==='Lagu buatanku')$('sJudul').value=f.name.replace(/\.[^.]+$/,'').slice(0,20)}
  catch(err){$('sFNama').textContent='file tidak bisa dibaca, coba MP3';audio=null}};
 function nadaDari(buf,mulai,lama){
  const SR=11025,sr=buf.sampleRate,st=Math.floor(mulai*sr),en=Math.min(buf.length,Math.floor((mulai+lama)*sr)),k=sr/SR;
  const ch=[...Array(buf.numberOfChannels).keys()].map(i=>buf.getChannelData(i)),n=Math.floor((en-st)/k),x=new Float32Array(n);
  for(let i=0;i<n;i++){let s=0;const a=st+Math.floor(i*k);for(const c of ch)s+=c[a];x[i]=s/ch.length}
  const W=1024,H=441,fr=[],rr=[];let tot=0;for(let i=0;i<n;i++)tot+=x[i]*x[i];const rmsAll=Math.sqrt(tot/Math.max(1,n));
  const dmin=Math.floor(SR/1000),dmax=Math.floor(SR/90),dd=new Float32Array(dmax+1);
  for(let p=0;p+W+dmax<n;p+=H){let e=0;for(let i=W-H;i<W;i++)e+=x[p+i]*x[p+i];const rms=Math.sqrt(e/H);rr.push(rms);
   if(rms<rmsAll*.35){fr.push(-1);continue}
   let jum=0;dd[0]=1;for(let t=1;t<=dmax;t++){let s=0;for(let i=0;i<W;i+=2){const v=x[p+i]-x[p+i+t];s+=v*v}jum+=s;dd[t]=s*t/(jum||1)}
   let best=-1;for(let t=dmin;t<=dmax;t++)if(dd[t]<.18){while(t+1<=dmax&&dd[t+1]<dd[t])t++;best=t;break}
   if(best<0){fr.push(-1);continue}
   const f=SR/best;fr.push(Math.round(69+12*Math.log2(f/440)))}
  const md=fr.map((v,i)=>{const w=fr.slice(Math.max(0,i-2),i+3).filter(q=>q>0);if(v<0&&w.length<3)return -1;if(!w.length)return -1;w.sort((a,b)=>a-b);return w[w.length>>1]});
  const ons=rr.map((v,i)=>i>1&&v>rr[i-1]*1.25&&Math.min(rr[i-1],rr[i-2])<Math.max(...rr.slice(Math.max(0,i-6),i))*.75);
  const fms=H/SR*1000,notes=[];md.forEach((v,i)=>{const l=notes[notes.length-1];if(l&&l.m===v&&!ons[i])l.ms+=fms;else notes.push({m:v,ms:fms})});
  const rapi=[];for(const q of notes){if(q.ms<90&&rapi.length){rapi[rapi.length-1].ms+=q.ms;continue}rapi.push(q)}
  const nyata=rapi.filter(q=>q.m>0).map(q=>q.m).sort((a,b)=>a-b),tengah=nyata[nyata.length>>1]||76,geser=12*Math.round((78-tengah)/12);
  return rapi.map(q=>({m:q.m>0?q.m+geser:-1,ms:q.ms}))}
 $('sAmbil').onclick=()=>{if(!audio){toast('!','Pilih file musik dulu','MP3 / M4A / WAV');return}
  $('sInfo').textContent='Mendengarkan musik… (beberapa detik)';
  setTimeout(()=>{const hasil=nadaDari(audio,+$('sMulai').value,panjang),bpm=+$('sBpm').value;
   lagu=hasil.slice(0,200).map(q=>({m:q.m,d:Math.round(q.ms/(60000/bpm)*100)/100,l:true}));tampil();
   toast('🎼','Nada diambil',lagu.filter(q=>q.m>=0).length+' nada · coba DENGAR DI HP dulu')},50)};
 $('sKosong').onclick=()=>{if(lagu.length&&!window.confirm)return;lagu=[];tampil()};
 $('sBpm').oninput=()=>{$('sBpmV').textContent=$('sBpm').value;tampil()};
 $('sJudul').oninput=simpan;

 $('sUbah').onclick=()=>{const t=$('sAngka').value.trim().split(/\s+/).filter(Boolean),baru=[],SKALA=[0,0,2,4,5,7,9,11];
  for(const k of t){if(/^-+$/.test(k)){if(baru.length)baru[baru.length-1].d+=k.length;continue}
   const m=k.match(/^([0-7])(['’]*)(,*)(_*)$/);if(!m)continue;const n=+m[1];let d=1/Math.pow(2,m[4].length);
   baru.push({m:n===0?-1:72+SKALA[n]+12*m[2].length-12*m[3].length,d})}
  if(!baru.length){toast('!','Tidak ada nada terbaca','contoh: 1 2 3 1 1 2 3 1');return}
  lagu=baru.slice(0,128);tampil();toast('🎹','Not angka diubah',lagu.length+' nada')};
 $('sDengar').onclick=()=>{if(!lagu.length)return;if(!ac)try{ac=new (window.AudioContext||window.webkitAudioContext)()}catch(e){}
  if(!ac)return;let t=ac.currentTime+.05;const sp=$('sNot').children;
  mainT.forEach(clearTimeout);mainT=[];lagu.forEach((n,i)=>{const d=ms(n.d);if(n.m>=0)bunyi(frek(n.m),n.l?d*1.1:d,t);
   mainT.push(setTimeout(()=>{[...sp].forEach(x=>x.classList.toggle('on',+x.dataset.i===i))},(t-ac.currentTime)*1000));t+=d/1000})};
 $('sKirim').onclick=()=>{if(!lagu.length){toast('!','Lagu masih kosong','ketuk piano dulu');return}
  const j=($('sJudul').value||'Lagu buatanku').replace(/[|;,]/g,' ').normalize('NFKD').replace(/[^\x20-\x7e]/g,'').slice(0,20)||'Lagu buatanku';
  let isi=lagu.map(n=>{const d=Math.round(ms(n.d));if(n.m<0)return '0,'+d;if(n.l)return frek(n.m)+','+d;const on=Math.round(d*.86);return frek(n.m)+','+on+';0,'+(d-on)});
  let jml=0;isi=isi.filter(x=>(jml+=x.split(';').length)<=400);const potong=isi.length<lagu.length;isi=isi.join(';');
  if(potong)toast('!','Lagu dipotong','memori alat maks ±400 nada');
  kirim('lagukirim:'+j+'|'+isi);if(demo&&C){C.lj=j;daftarLagu()}toast('🎵','Lagu dikirim ke alat',j+' · diputar sekarang');buzz([15,30,15])};
 $('fStudio').onclick=()=>{$('sSheet').classList.add('buka');tampil();suara('klik')};
 $('sTutup').onclick=()=>$('sSheet').classList.remove('buka');
 tampil();return{}
})();
