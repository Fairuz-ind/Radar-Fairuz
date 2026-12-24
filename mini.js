const {minify}=require('html-minifier-terser'),fs=require('fs');
minify(fs.readFileSync(process.argv[2],'utf8'),{collapseWhitespace:true,removeComments:true,minifyCSS:true,minifyJS:{compress:{passes:2},mangle:true},removeAttributeQuotes:true,removeRedundantAttributes:true,useShortDoctype:true}).then(o=>fs.writeFileSync(process.argv[3],o));
