const JUDUL=["Twinkle Twinkle", "Happy Birthday", "Ode to Joy", "Jingle Bells", "Mars Robot", "Fur Elise", "Mary Had a Little Lamb", "Frere Jacques", "London Bridge", "Row Row Row Your Boat", "When the Saints", "We Wish You a Merry Christmas", "Silent Night", "Patroli Malam", "Radar Joget"];
function daftarLagu(){const ku=C&&C.lj?`<div class="lr ku" data-i="100"><b>★ ${C.lj.replace(/[<>&]/g,'')}</b><button class="gl" data-lg="100" aria-label="Putar lagu buatanmu">▶</button></div>`:'';
 $('fLagu').innerHTML=ku+JUDUL.map((j,i)=>`<div class="lr" data-i="${i}"><b>${j}</b><button class="gl" data-lg="${i}" aria-label="Putar ${j}">▶</button></div>`).join('')}
daftarLagu();
$('fLagu').onclick=e=>{const b=e.target.closest('[data-lg]');if(!b)return;const i=+b.dataset.lg;kirim('lagu:'+(S.lg===i?-1:i));suara('klik');buzz(10)};
$('fVideo').onclick=()=>{$('vSheet').classList.add('buka');suara('klik')};
$('fRetas').onclick=()=>{kirim('retas');toast('💻','Layar diretas!','kembali normal dalam 6 detik');buzz([20,40,20])};
$('fIkut').onclick=()=>{kirim('ikut:'+(S.ik?0:1));$('fIkut').classList.toggle('on',!S.ik);suara('klik');buzz(10)};
function fiturUI(m){$('fIkut').classList.toggle('on',!!m.ik);
 document.querySelectorAll('#fLagu .lr').forEach(r=>{const on=+r.dataset.i===m.lg;r.classList.toggle('on',on);r.querySelector('button').textContent=on?'■':'▶'})}
setInterval(()=>{const d=new Date(),ny=new Date(d.getFullYear()+1,0,1),s=Math.max(0,Math.floor((ny-d)/1000));
 $('fTb').textContent=`${Math.floor(s/86400)} hari ${String(Math.floor(s%86400/3600)).padStart(2,'0')}:${String(Math.floor(s%3600/60)).padStart(2,'0')} lagi menuju ${ny.getFullYear()}`},1000);
