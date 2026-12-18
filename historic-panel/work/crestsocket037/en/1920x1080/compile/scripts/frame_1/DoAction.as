stop();
var clicked=-1;var hovered=-1;var highlights=[];var meters=[];var controller=false;var displayedPage=-1;
var ivory = 0xEEECE5;
var muted = 0xB5B5AE;
var pink = 0xD2C6B4;
var silver = 0x9C9292;
var layoutX=1;var layoutY=1;var stageUnits=1.5;
// Injected at build time from the same glyphs as the exported symbols.
var widths = {};
widths[32]=12;
widths[33]=17;
widths[34]=19;
widths[35]=28;
widths[36]=28;
widths[37]=45;
widths[38]=38;
widths[39]=10;
widths[40]=18;
widths[41]=18;
widths[42]=23;
widths[43]=28;
widths[44]=16;
widths[45]=17;
widths[46]=17;
widths[47]=18;
widths[48]=27;
widths[49]=23;
widths[50]=27;
widths[51]=27;
widths[52]=27;
widths[53]=28;
widths[54]=27;
widths[55]=27;
widths[56]=28;
widths[57]=27;
widths[58]=17;
widths[59]=16;
widths[60]=28;
widths[61]=29;
widths[62]=28;
widths[63]=22;
widths[65]=36;
widths[66]=33;
widths[67]=34;
widths[68]=37;
widths[69]=31;
widths[70]=30;
widths[71]=36;
widths[72]=41;
widths[73]=19;
widths[74]=20;
widths[75]=36;
widths[76]=30;
widths[77]=47;
widths[78]=39;
widths[79]=38;
widths[80]=32;
widths[81]=38;
widths[82]=35;
widths[83]=27;
widths[84]=33;
widths[85]=39;
widths[86]=36;
widths[87]=53;
widths[88]=35;
widths[89]=33;
widths[90]=30;
widths[91]=17;
widths[93]=17;
widths[95]=28;
widths[97]=27;
widths[98]=31;
widths[99]=26;
widths[100]=31;
widths[101]=27;
widths[102]=19;
widths[103]=28;
widths[104]=33;
widths[105]=16;
widths[106]=14;
widths[107]=31;
widths[108]=17;
widths[109]=47;
widths[110]=33;
widths[111]=29;
widths[112]=31;
widths[113]=30;
widths[114]=24;
widths[115]=22;
widths[116]=18;
widths[117]=31;
widths[118]=28;
widths[119]=42;
widths[120]=29;
widths[121]=28;
widths[122]=25;
widths[123]=19;
widths[124]=15;
widths[125]=18;
widths[126]=29;
widths[183]=17;
widths[215]=48;
widths[8211]=27;
widths[8212]=43;
widths[8217]=48;
widths[8220]=48;
widths[8221]=48;
widths[8230]=48;
widths[8249]=16;
widths[8250]=16;
widths[8592]=48;
widths[8594]=48;
widths[8722]=28;
widths[9670]=48;
widths[12288]=48;
widths[12289]=48;
widths[12290]=48;
widths[12300]=48;
widths[12301]=48;
widths[19968]=48;
widths[19969]=48;
widths[19977]=48;
widths[19978]=48;
widths[19979]=48;
widths[19981]=48;
widths[19982]=48;
widths[19987]=48;
widths[19988]=48;
widths[20004]=48;
widths[20010]=48;
widths[20013]=48;
widths[20020]=48;
widths[20026]=48;
widths[20027]=48;
widths[20029]=48;
widths[20037]=48;
widths[20041]=48;
widths[20043]=48;
widths[20056]=48;
widths[20063]=48;
widths[20064]=48;
widths[20083]=48;
widths[20102]=48;
widths[20108]=48;
widths[20110]=48;
widths[20114]=48;
widths[20116]=48;
widths[20122]=48;
widths[20123]=48;
widths[20129]=48;
widths[20132]=48;
widths[20135]=48;
widths[20139]=48;
widths[20142]=48;
widths[20146]=48;
widths[20154]=48;
widths[20165]=48;
widths[20173]=48;
widths[20174]=48;
widths[20182]=48;
widths[20196]=48;
widths[20197]=48;
widths[20214]=48;
widths[20219]=48;
widths[20221]=48;
widths[20237]=48;
widths[20248]=48;
widths[20250]=48;
widths[20256]=48;
widths[20260]=48;
widths[20262]=48;
widths[20272]=48;
widths[20294]=48;
widths[20301]=48;
widths[20302]=48;
widths[20303]=48;
widths[20307]=48;
widths[20309]=48;
widths[20313]=48;
widths[20316]=48;
widths[20320]=48;
widths[20351]=48;
widths[20363]=48;
widths[20379]=48;
widths[20381]=48;
widths[20391]=48;
widths[20405]=48;
widths[20415]=48;
widths[20445]=48;
widths[20449]=48;
widths[20462]=48;
widths[20493]=48;
widths[20498]=48;
widths[20505]=48;
widths[20540]=48;
widths[20572]=48;
widths[20648]=48;
widths[20801]=48;
widths[20803]=48;
widths[20805]=48;
widths[20808]=48;
widths[20809]=48;
widths[20813]=48;
widths[20817]=48;
widths[20837]=48;
widths[20840]=48;
widths[20843]=48;
widths[20844]=48;
widths[20849]=48;
widths[20851]=48;
widths[20854]=48;
widths[20855]=48;
widths[20860]=48;
widths[20861]=48;
widths[20869]=48;
widths[20876]=48;
widths[20877]=48;
widths[20889]=48;
widths[20912]=48;
widths[20914]=48;
widths[20915]=48;
widths[20919]=48;
widths[20934]=48;
widths[20943]=48;
widths[20960]=48;
widths[20964]=48;
widths[20986]=48;
widths[20987]=48;
widths[20998]=48;
widths[20999]=48;
widths[21015]=48;
widths[21017]=48;
widths[21019]=48;
widths[21021]=48;
widths[21024]=48;
widths[21028]=48;
widths[21033]=48;
widths[21035]=48;
widths[21040]=48;
widths[21046]=48;
widths[21047]=48;
widths[21051]=48;
widths[21058]=48;
widths[21069]=48;
widths[21073]=48;
widths[21097]=48;
widths[21147]=48;
widths[21151]=48;
widths[21152]=48;
widths[21153]=48;
widths[21160]=48;
widths[21161]=48;
widths[21169]=48;
widths[21191]=48;
widths[21215]=48;
widths[21246]=48;
widths[21253]=48;
widths[21270]=48;
widths[21305]=48;
widths[21306]=48;
widths[21319]=48;
widths[21322]=48;
widths[21326]=48;
widths[21333]=48;
widths[21344]=48;
widths[21355]=48;
widths[21363]=48;
widths[21364]=48;
widths[21365]=48;
widths[21368]=48;
widths[21382]=48;
widths[21407]=48;
widths[21450]=48;
widths[21451]=48;
widths[21452]=48;
widths[21457]=48;
widths[21462]=48;
widths[21463]=48;
widths[21464]=48;
widths[21472]=48;
widths[21475]=48;
widths[21478]=48;
widths[21482]=48;
widths[21484]=48;
widths[21487]=48;
widths[21488]=48;
widths[21490]=48;
widths[21491]=48;
widths[21495]=48;
widths[21508]=48;
widths[21512]=48;
widths[21516]=48;
widths[21517]=48;
widths[21518]=48;
widths[21521]=48;
widths[21527]=48;
widths[21534]=48;
widths[21542]=48;
widths[21547]=48;
widths[21548]=48;
widths[21551]=48;
widths[21560]=48;
widths[21564]=48;
widths[21608]=48;
widths[21619]=48;
widths[21628]=48;
widths[21629]=48;
widths[21644]=48;
widths[21650]=48;
widths[21697]=48;
widths[21709]=48;
widths[21796]=48;
widths[21830]=48;
widths[22120]=48;
widths[22218]=48;
widths[22235]=48;
widths[22238]=48;
widths[22240]=48;
widths[22260]=48;
widths[22266]=48;
widths[22269]=48;
widths[22270]=48;
widths[22312]=48;
widths[22330]=48;
widths[22343]=48;
widths[22362]=48;
widths[22411]=48;
widths[22522]=48;
widths[22622]=48;
widths[22635]=48;
widths[22686]=48;
widths[22788]=48;
widths[22791]=48;
widths[22797]=48;
widths[22806]=48;
widths[22810]=48;
widths[22812]=48;
widths[22815]=48;
widths[22823]=48;
widths[22825]=48;
widths[22826]=48;
widths[22830]=48;
widths[22833]=48;
widths[22836]=48;
widths[22842]=48;
widths[22855]=48;
widths[22865]=48;
widths[22870]=48;
widths[22871]=48;
widths[22899]=48;
widths[22902]=48;
widths[22904]=48;
widths[22905]=48;
widths[22909]=48;
widths[22914]=48;
widths[22922]=48;
widths[22987]=48;
widths[23068]=48;
widths[23072]=48;
widths[23081]=48;
widths[23376]=48;
widths[23381]=48;
widths[23384]=48;
widths[23398]=48;
widths[23427]=48;
widths[23432]=48;
widths[23433]=48;
widths[23436]=48;
widths[23450]=48;
widths[23454]=48;
widths[23475]=48;
widths[23478]=48;
widths[23481]=48;
widths[23544]=48;
widths[23545]=48;
widths[23556]=48;
widths[23558]=48;
widths[23567]=48;
widths[23569]=48;
widths[23578]=48;
widths[23601]=48;
widths[23610]=48;
widths[23613]=48;
widths[23614]=48;
widths[23616]=48;
widths[23617]=48;
widths[23618]=48;
widths[23637]=48;
widths[23646]=48;
widths[24029]=48;
widths[24037]=48;
widths[24038]=48;
widths[24046]=48;
widths[24049]=48;
widths[24050]=48;
widths[24065]=48;
widths[24067]=48;
widths[24093]=48;
widths[24102]=48;
widths[24120]=48;
widths[24133]=48;
widths[24179]=48;
widths[24180]=48;
widths[24182]=48;
widths[24187]=48;
widths[24212]=48;
widths[24213]=48;
widths[24230]=48;
widths[24310]=48;
widths[24314]=48;
widths[24320]=48;
widths[24335]=48;
widths[24339]=48;
widths[24341]=48;
widths[24369]=48;
widths[24378]=48;
widths[24402]=48;
widths[24403]=48;
widths[24405]=48;
widths[24418]=48;
widths[24425]=48;
widths[24433]=48;
widths[24443]=48;
widths[24448]=48;
widths[24452]=48;
widths[24453]=48;
widths[24459]=48;
widths[24471]=48;
widths[24490]=48;
widths[24503]=48;
widths[24515]=48;
widths[24517]=48;
widths[24535]=48;
widths[24536]=48;
widths[24537]=48;
widths[24555]=48;
widths[24576]=48;
widths[24577]=48;
widths[24594]=48;
widths[24615]=48;
widths[24635]=48;
widths[24656]=48;
widths[24674]=48;
widths[24687]=48;
widths[24694]=48;
widths[24785]=48;
widths[24807]=48;
widths[24840]=48;
widths[24847]=48;
widths[24863]=48;
widths[24868]=48;
widths[24930]=48;
widths[24944]=48;
widths[25103]=48;
widths[25104]=48;
widths[25105]=48;
widths[25110]=48;
widths[25112]=48;
widths[25140]=48;
widths[25151]=48;
widths[25152]=48;
widths[25163]=48;
widths[25165]=48;
widths[25170]=48;
widths[25171]=48;
widths[25187]=48;
widths[25191]=48;
widths[25195]=48;
widths[25206]=48;
widths[25209]=48;
widths[25214]=48;
widths[25216]=48;
widths[25226]=48;
widths[25239]=48;
widths[25252]=48;
widths[25285]=48;
widths[25307]=48;
widths[25317]=48;
widths[25321]=48;
widths[25324]=48;
widths[25345]=48;
widths[25351]=48;
widths[25353]=48;
widths[25377]=48;
widths[25380]=48;
widths[25423]=48;
widths[25429]=48;
widths[25439]=48;
widths[25442]=48;
widths[25454]=48;
widths[25490]=48;
widths[25506]=48;
widths[25509]=48;
widths[25511]=48;
widths[25512]=48;
widths[25551]=48;
widths[25552]=48;
widths[25554]=48;
widths[25645]=48;
widths[25749]=48;
widths[25758]=48;
widths[25764]=48;
widths[25773]=48;
widths[25805]=48;
widths[25903]=48;
widths[25910]=48;
widths[25913]=48;
widths[25915]=48;
widths[25918]=48;
widths[25928]=48;
widths[25932]=48;
widths[25968]=48;
widths[25972]=48;
widths[25991]=48;
widths[26007]=48;
widths[26029]=48;
widths[26032]=48;
widths[26041]=48;
widths[26045]=48;
widths[26063]=48;
widths[26080]=48;
widths[26085]=48;
widths[26087]=48;
widths[26102]=48;
widths[26126]=48;
widths[26131]=48;
widths[26143]=48;
widths[26144]=48;
widths[26159]=48;
widths[26174]=48;
widths[26222]=48;
widths[26223]=48;
widths[26242]=48;
widths[26263]=48;
widths[26292]=48;
widths[26333]=48;
widths[26356]=48;
widths[26367]=48;
widths[26368]=48;
widths[26376]=48;
widths[26377]=48;
widths[26381]=48;
widths[26395]=48;
widths[26399]=48;
widths[26408]=48;
widths[26410]=48;
widths[26412]=48;
widths[26415]=48;
widths[26426]=48;
widths[26434]=48;
widths[26448]=48;
widths[26463]=48;
widths[26465]=48;
widths[26469]=48;
widths[26494]=48;
widths[26495]=48;
widths[26524]=48;
widths[26579]=48;
widths[26597]=48;
widths[26631]=48;
widths[26639]=48;
widths[26641]=48;
widths[26646]=48;
widths[26679]=48;
widths[26680]=48;
widths[26681]=48;
widths[26684]=48;
widths[26694]=48;
widths[26723]=48;
widths[26816]=48;
widths[26834]=48;
widths[27010]=48;
widths[27048]=48;
widths[27099]=48;
widths[27133]=48;
widths[27169]=48;
widths[27425]=48;
widths[27442]=48;
widths[27454]=48;
widths[27490]=48;
widths[27491]=48;
widths[27492]=48;
widths[27493]=48;
widths[27494]=48;
widths[27515]=48;
widths[27530]=48;
widths[27531]=48;
widths[27542]=48;
widths[27573]=48;
widths[27585]=48;
widths[27599]=48;
widths[27602]=48;
widths[27604]=48;
widths[27605]=48;
widths[27668]=48;
widths[27700]=48;
widths[27704]=48;
widths[27714]=48;
widths[27801]=48;
widths[27809]=48;
widths[27835]=48;
widths[27839]=48;
widths[27849]=48;
widths[27852]=48;
widths[27861]=48;
widths[27873]=48;
widths[27880]=48;
widths[27891]=48;
widths[27963]=48;
widths[27966]=48;
widths[27969]=48;
widths[27979]=48;
widths[27987]=48;
widths[28023]=48;
widths[28040]=48;
widths[28044]=48;
widths[28082]=48;
widths[28139]=48;
widths[28145]=48;
widths[28151]=48;
widths[28155]=48;
widths[28165]=48;
widths[28170]=48;
widths[28176]=48;
widths[28193]=48;
widths[28216]=48;
widths[28304]=48;
widths[28335]=48;
widths[28369]=48;
widths[28378]=48;
widths[28385]=48;
widths[28448]=48;
widths[28508]=48;
widths[28526]=48;
widths[28608]=48;
widths[28779]=48;
widths[28781]=48;
widths[28784]=48;
widths[28789]=48;
widths[28825]=48;
widths[28857]=48;
widths[28860]=48;
widths[28861]=48;
widths[28908]=48;
widths[28909]=48;
widths[28976]=48;
widths[29031]=48;
widths[29226]=48;
widths[29233]=48;
widths[29255]=48;
widths[29256]=48;
widths[29282]=48;
widths[29287]=48;
widths[29289]=48;
widths[29305]=48;
widths[29359]=48;
widths[29366]=48;
widths[29378]=48;
widths[29417]=48;
widths[29420]=48;
widths[29436]=48;
widths[29454]=48;
widths[29575]=48;
widths[29609]=48;
widths[29611]=48;
widths[29616]=48;
widths[29702]=48;
widths[29983]=48;
widths[29992]=48;
widths[30001]=48;
widths[30002]=48;
widths[30007]=48;
widths[30011]=48;
widths[30028]=48;
widths[30041]=48;
widths[30103]=48;
widths[30142]=48;
widths[30149]=48;
widths[30165]=48;
widths[30331]=48;
widths[30334]=48;
widths[30340]=48;
widths[30343]=48;
widths[30382]=48;
widths[30410]=48;
widths[30417]=48;
widths[30422]=48;
widths[30446]=48;
widths[30452]=48;
widths[30456]=48;
widths[30475]=48;
widths[30495]=48;
widths[30519]=48;
widths[30524]=48;
widths[30528]=48;
widths[30555]=48;
widths[30561]=48;
widths[30693]=48;
widths[30701]=48;
widths[30707]=48;
widths[30784]=48;
widths[30830]=48;
widths[30860]=48;
widths[30896]=48;
widths[31034]=48;
widths[31062]=48;
widths[31069]=48;
widths[31070]=48;
widths[31105]=48;
widths[31119]=48;
widths[31163]=48;
widths[31181]=48;
widths[31186]=48;
widths[31215]=48;
widths[31227]=48;
widths[31243]=48;
widths[31245]=48;
widths[31354]=48;
widths[31359]=48;
widths[31361]=48;
widths[31363]=48;
widths[31435]=48;
widths[31526]=48;
widths[31532]=48;
widths[31561]=48;
widths[31579]=48;
widths[31639]=48;
widths[31649]=48;
widths[31867]=48;
widths[31881]=48;
widths[31934]=48;
widths[31995]=48;
widths[32032]=48;
widths[32034]=48;
widths[32047]=48;
widths[32418]=48;
widths[32422]=48;
widths[32423]=48;
widths[32426]=48;
widths[32441]=48;
widths[32447]=48;
widths[32451]=48;
widths[32452]=48;
widths[32454]=48;
widths[32456]=48;
widths[32463]=48;
widths[32467]=48;
widths[32473]=48;
widths[32479]=48;
widths[32487]=48;
widths[32490]=48;
widths[32493]=48;
widths[32500]=48;
widths[32511]=48;
widths[32531]=48;
widths[32534]=48;
widths[32538]=48;
widths[32553]=48;
widths[32570]=48;
widths[32593]=48;
widths[32618]=48;
widths[32622]=48;
widths[32709]=48;
widths[32764]=48;
widths[32773]=48;
widths[32784]=48;
widths[32791]=48;
widths[32852]=48;
widths[32905]=48;
widths[32922]=48;
widths[32923]=48;
widths[32929]=48;
widths[32932]=48;
widths[32960]=48;
widths[33016]=48;
widths[33021]=48;
widths[33033]=48;
widths[33050]=48;
widths[33073]=48;
widths[33080]=48;
widths[33104]=48;
widths[33108]=48;
widths[33145]=48;
widths[33152]=48;
widths[33192]=48;
widths[33216]=48;
widths[33258]=48;
widths[33267]=48;
widths[33268]=48;
widths[33310]=48;
widths[33394]=48;
widths[33410]=48;
widths[33509]=48;
widths[33539]=48;
widths[33550]=48;
widths[33616]=48;
widths[33647]=48;
widths[33713]=48;
widths[33719]=48;
widths[33756]=48;
widths[33829]=48;
widths[34013]=48;
widths[34255]=48;
widths[34382]=48;
widths[34432]=48;
widths[34678]=48;
widths[34880]=48;
widths[34892]=48;
widths[34913]=48;
widths[34915]=48;
widths[34917]=48;
widths[34920]=48;
widths[34987]=48;
widths[35010]=48;
widths[35013]=48;
widths[35028]=48;
widths[35064]=48;
widths[35199]=48;
widths[35201]=48;
widths[35206]=48;
widths[35265]=48;
widths[35266]=48;
widths[35268]=48;
widths[35270]=48;
widths[35272]=48;
widths[35273]=48;
widths[35282]=48;
widths[35299]=48;
widths[35302]=48;
widths[35745]=48;
widths[35748]=48;
widths[35753]=48;
widths[35758]=48;
widths[35760]=48;
widths[35768]=48;
widths[35774]=48;
widths[35777]=48;
widths[35781]=48;
widths[35786]=48;
widths[35797]=48;
widths[35813]=48;
widths[35814]=48;
widths[35825]=48;
widths[35828]=48;
widths[35831]=48;
widths[35834]=48;
widths[35835]=48;
widths[35843]=48;
widths[35905]=48;
widths[35937]=48;
widths[36127]=48;
widths[36133]=48;
widths[36136]=48;
widths[36148]=48;
widths[36149]=48;
widths[36153]=48;
widths[36164]=48;
widths[36171]=48;
widths[36182]=48;
widths[36196]=48;
widths[36208]=48;
widths[36215]=48;
widths[36229]=48;
widths[36234]=48;
widths[36275]=48;
widths[36291]=48;
widths[36317]=48;
widths[36319]=48;
widths[36328]=48;
widths[36335]=48;
widths[36339]=48;
widths[36394]=48;
widths[36523]=48;
widths[36527]=48;
widths[36712]=48;
widths[36716]=48;
widths[36718]=48;
widths[36731]=48;
widths[36733]=48;
widths[36741]=48;
widths[36753]=48;
widths[36755]=48;
widths[36793]=48;
widths[36798]=48;
widths[36801]=48;
widths[36807]=48;
widths[36816]=48;
widths[36817]=48;
widths[36820]=48;
widths[36824]=48;
widths[36825]=48;
widths[36827]=48;
widths[36828]=48;
widths[36830]=48;
widths[36861]=48;
widths[36864]=48;
widths[36866]=48;
widths[36867]=48;
widths[36873]=48;
widths[36879]=48;
widths[36880]=48;
widths[36884]=48;
widths[36890]=48;
widths[36895]=48;
widths[36896]=48;
widths[36947]=48;
widths[36951]=48;
widths[36981]=48;
widths[36991]=48;
widths[37096]=48;
widths[37197]=48;
widths[37319]=48;
widths[37322]=48;
widths[37325]=48;
widths[37326]=48;
widths[37327]=48;
widths[37329]=48;
widths[38062]=48;
widths[38144]=48;
widths[38145]=48;
widths[38190]=48;
widths[38203]=48;
widths[38271]=48;
widths[38376]=48;
widths[38378]=48;
widths[38381]=48;
widths[38388]=48;
widths[38400]=48;
widths[38408]=48;
widths[38431]=48;
widths[38449]=48;
widths[38451]=48;
widths[38452]=48;
widths[38453]=48;
widths[38454]=48;
widths[38468]=48;
widths[38469]=48;
widths[38477]=48;
widths[38480]=48;
widths[38500]=48;
widths[38519]=48;
widths[38543]=48;
widths[38544]=48;
widths[38548]=48;
widths[38598]=48;
widths[38656]=48;
widths[38684]=48;
widths[38706]=48;
widths[38750]=48;
widths[38754]=48;
widths[38772]=48;
widths[38887]=48;
widths[39029]=48;
widths[39033]=48;
widths[39035]=48;
widths[39039]=48;
widths[39044]=48;
widths[39068]=48;
widths[39069]=48;
widths[39118]=48;
widths[39134]=48;
widths[39135]=48;
widths[39269]=48;
widths[39281]=48;
widths[39295]=48;
widths[39318]=48;
widths[39547]=48;
widths[39564]=48;
widths[39569]=48;
widths[39588]=48;
widths[39592]=48;
widths[39612]=48;
widths[39640]=48;
widths[39740]=48;
widths[39746]=48;
widths[39749]=48;
widths[39764]=48;
widths[40479]=48;
widths[40483]=48;
widths[40644]=48;
widths[40664]=48;
widths[40857]=48;
widths[65285]=48;
widths[65288]=48;
widths[65289]=48;
widths[65291]=48;
widths[65292]=48;
widths[65295]=48;
widths[65306]=48;
widths[65307]=48;
widths[65311]=48;
widths[65374]=48;;
function clip(parent, name, x, y) {
    var c=parent.createEmptyMovieClip(name,parent.getNextHighestDepth());
    c._x=x; c._y=y; return c;
}
function box(c,x,y,w,h,color,alpha) {
    c.lineStyle();c.beginFill(color,alpha);c.moveTo(x,y);c.lineTo(x+w,y);
    c.lineTo(x+w,y+h);c.lineTo(x,y+h);c.lineTo(x,y);c.endFill();
}
function line(c,x1,y1,x2,y2,color,alpha) {
    c.lineStyle(1,color,alpha);c.moveTo(x1,y1);c.lineTo(x2,y2);c.lineStyle();
}
function diamond(c,x,y,r,color) {
    c.lineStyle(1,color,90);c.moveTo(x,y-r);c.lineTo(x+r,y);c.lineTo(x,y+r);c.lineTo(x-r,y);c.lineTo(x,y-r);c.lineStyle();
}
function rule(c,x,y,w) {
    line(c,x,y,x+w,y,silver,83);diamond(c,x,y,4,silver);diamond(c,x+w,y,4,silver);
}
function ribbon(c,x,y,w,h,fill,alpha) {
    c.lineStyle(1,silver,80);c.beginFill(fill,alpha);c.moveTo(x+8,y);c.lineTo(x+w-8,y);
    c.lineTo(x+w,y+h/2);c.lineTo(x+w-8,y+h);c.lineTo(x+8,y+h);c.lineTo(x,y+h/2);c.lineTo(x+8,y);c.endFill();c.lineStyle();
}
var labels={};var groups={};
for(var bi=0;bi<10;bi++){
 var rows=_root["psqText"+bi].split("\n");
 for(var ri=0;ri<rows.length;ri++){var fields=rows[ri].split("\t");if(fields.length!=2)continue;
 var key=fields[0];labels["_"+key]=fields[1];
 if(key.length<2 || key.length>65)continue;
 var index="_"+key.charCodeAt(0);if(groups[index]==undefined)groups[index]=[];
 groups[index].push(key);}
}
var more=_root.psqWidths.split(",");
for(var wi=0;wi<more.length;wi++){var pair=more[wi].split(":");if(pair.length==2)widths[Number(pair[0])]=Number(pair[1]);}
function psqText(str){
 var known=labels["_"+str];if(known!=undefined)return known;
 var out="";var saw=false;
 for(var pos=0;pos<str.length;){var code=str.charCodeAt(pos);var candidates=groups["_"+code];var hit="";
 for(var j=0;j<candidates.length;j++){var key=candidates[j];if(str.substr(pos,key.length)==key){hit=key;break;}}
 if(hit!=""){out+=labels["_"+hit];pos+=hit.length;saw=true;}
 else{out+=str.charAt(pos++);}}
 return saw?out:str;
}
function textAt(c,str,x,y,w,size,color,align) {
    str=psqText(String(str));
    var holder=clip(c,"text"+c.getNextHighestDepth(),x,y);
    var advance=0;
    for(var i=0;i<str.length;i++){
        var k=str.charCodeAt(i);var width=widths[k];
        if(width!=undefined){
            var g=holder.attachMovie("g"+k,"g"+i,holder.getNextHighestDepth());
            if(g!=undefined){g._x=advance;new Color(g).setRGB(color);}
            advance+=width;
        }else{
            holder.createTextField("f"+i,holder.getNextHighestDepth(),advance,-1,76,64);
            var f=holder["f"+i];f.selectable=false;f.text=str.charAt(i);
            var fmt=new TextFormat("$EverywhereFont",48,color);f.setTextFormat(fmt);
            advance+=Math.max(18,f.textWidth);
        }
    }
    var pixels=Math.round(size*24/17);
    var scale=Math.min(pixels/(stageUnits*48),w/Math.max(1,advance));
    holder._xscale=holder._yscale=scale*100;
    if(align=="right")holder._x+=w-advance*scale;
    if(align=="center")holder._x+=(w-advance*scale)/2;
}
function surface(c,x,y,w,h){
    box(c,x,y,w,h,0x25202B,100);
    box(c,x,y,w,2,0x8E637A,70);
    line(c,x,y+h,x+w,y+h,0x655367,65);
}
function oct(s,x,y,r,color){
    var cut=r*0.44;s.lineStyle();s.beginFill(color,100);s.moveTo(x-r+cut,y-r);s.lineTo(x+r-cut,y-r);s.lineTo(x+r,y-r+cut);s.lineTo(x+r,y+r-cut);s.lineTo(x+r-cut,y+r);s.lineTo(x-r+cut,y+r);s.lineTo(x-r,y+r-cut);s.lineTo(x-r,y-r+cut);s.lineTo(x-r+cut,y-r);s.endFill();
}
function strokePath(d,p,color,weight){
 d.lineStyle(weight,color,100);d.moveTo(p[0],p[1]);
 for(var j=2;j<p.length;j+=2)d.lineTo(p[j],p[j+1]);d.lineStyle();
}
function plate(d,p,tone){
 d.beginFill(tone,100);d.moveTo(p[0],p[1]);for(var j=2;j<p.length;j+=2)d.lineTo(p[j],p[j+1]);d.lineTo(p[0],p[1]);d.endFill();
}
function sigil(c,n,x,y,size){
 var d=clip(c,"engraving"+c.getNextHighestDepth(),x,y);d._xscale=d._yscale=size*100;
 var light=0xE3D9C3;var mid=0xACA591;var shadow=0x696C64;var cut=0x242927;
 if(n==6){
 // Horned skull in profile: brow socket, notched nasal bones and open lower jaw.
 plate(d,[-20,-15,-6,-11,-13,-19,1,-12,8,-10,10,-6,20,-1,18,3,10,4,5,2,0,5,-4,12,-12,17,-9,7,-13,5,-10,-1,-17,-5,-9,-6],mid);
 plate(d,[-20,-15,-4,-9,7,-9,10,-6,4,-6,-2,-4,-6,-6],light);
 plate(d,[-7,-4,3,-6,1,-1,-5,1],cut);
 strokePath(d,[3,4,7,7,16,5,11,10,4,10,0,8,-5,14,-12,18],light,1.6);
 strokePath(d,[-12,3,-6,2,-8,7,-10,9],shadow,1.4);
 strokePath(d,[11,-3,18,0,15,1],cut,1.4);
 }else if(n==4){
 // Vascular heart: a tapered muscle with forked vessels and incised arteries.
 plate(d,[-10,-5,-6,-9,-1,-9,4,-12,9,-8,12,-1,10,7,4,15,-1,18,-8,11,-13,2],mid);
 plate(d,[-9,-7,-10,-15,-7,-17,-4,-10,0,-10,-2,-17,2,-19,5,-11,10,-14,12,-11,7,-6],light);
 strokePath(d,[-11,-1,-5,-5,1,-3,3,1,1,7,0,14],light,1.7);strokePath(d,[3,1,7,3,9,6],cut,1.4);
 strokePath(d,[0,7,-5,4,-8,4],cut,1.2);strokePath(d,[-10,5,-6,12,-1,16],shadow,1.2);
 }else if(n==1){
 // A split mineral cluster: planes of different brightness define the facets.
 plate(d,[-11,4,-10,-12,-4,-6,0,-19,5,-14,5,-3,13,-10,11,7,0,18],mid);
 plate(d,[0,-19,2,-11,0,14,-4,-5],light);plate(d,[2,-11,5,-14,4,0,0,14],shadow);
 plate(d,[-10,-12,-5,-4,-2,10,-7,4],shadow);plate(d,[13,-10,8,2,2,12,7,-3],light);
 strokePath(d,[-12,8,-1,18,11,11],light,1.2);
 }else if(n==5){
 // Recurved bow, taut string and diagonal shaft.
 strokePath(d,[-15,13,-15,8,-10,8,-6,3,-4,-5,3,-10,10,-11,13,-15,17,-14],mid,3.1);
 strokePath(d,[-15,13,-10,9,-6,5,-5,-1],light,1.3);strokePath(d,[3,-10,10,-12,13,-15],light,1.2);
 strokePath(d,[-15,13,2,2,17,-14],shadow,1.25);
 strokePath(d,[-9,-9,11,11],light,1.7);plate(d,[13,13,6,11,10,9,11,6],light);
 strokePath(d,[-8,-8,-12,-8,-14,-11,-11,-11,-12,-14,-9,-12,-8,-8],mid,1.3);
 }else if(n==2){
 // A balance with suspended metal pans.
 strokePath(d,[0,-18,0,11,-7,16,7,16,0,11],light,2);
 strokePath(d,[-15,-6,-12,-8,11,-12,15,-10],mid,2.4);
 strokePath(d,[-12,-7,-18,4,-7,4,-12,-7],mid,1.2);plate(d,[-19,4,-6,4,-9,8,-15,8],light);
 strokePath(d,[11,-11,6,0,17,0,11,-11],mid,1.2);plate(d,[5,0,18,0,15,4,9,4],light);
 }else{
 // Dividers laid across a graduated arc.
 d.lineStyle(1.4,mid,100);d.moveTo(-14,5);d.curveTo(-1,18,14,3);d.lineStyle();
 for(var i=0;i<5;i++){var t=(42+i*23)*Math.PI/180;strokePath(d,[13*Math.cos(t),13*Math.sin(t),16*Math.cos(t),16*Math.sin(t)],shadow,1.2);}
 plate(d,[-2,-12,-15,17,-10,12,1,-8],light);plate(d,[2,-12,13,17,12,9,5,-8],mid);
 diamond(d,1,-12,4.2,light);diamond(d,1,-12,1.8,cut);strokePath(d,[1,-16,1,-19],light,2);
 }
}
function upgradeIcon(c,id,x,y,w,h,n){
 var cx=w/2;var cy=h/2;var g=clip(c,"incision"+c.getNextHighestDepth(),x,y);
 line(g,2,h-4,w-3,h-4,0xD9C29E,90);line(g,2,h-7,2,h-4,0xD9C29E,90);g._alpha=0;
 var s=clip(c,"engravedKey"+c.getNextHighestDepth(),x,y);box(s,0,0,w,h,0x252A28,1);
 sigil(s,id==77?6:n,cx,cy,Math.min(w,h)/43);
 if(id<0){s._alpha=42;return;}highlights[id]=g;wire(s,g,id);
}

function purchaseSheet(c,x,y,w,h,n){
 var shade=clip(c,"purchaseDim",0,0);box(shade,0,0,1280*layoutX,720*layoutY,0x110C15,86);
 shade.onRelease=function(){};shade.useHandCursor=false;box(shade,x+4,y+6,w,h,0x0D0A10,85);box(shade,x,y,w,h,0x997282,100);box(shade,x+1,y+1,w-2,h-2,0x222729,100);
 line(shade,x+37*layoutX,y+204*layoutY,x+w-37*layoutX,y+204*layoutY,0x845D70,72);
 sigil(shade,n,x+47*layoutX,y+39*layoutY,1);
}

function medallionDisk(g,r,dy){
    var k=0.41421356*r;
    var m=0.70710678*r;
    g.moveTo(r,dy);
    g.curveTo(r,k+dy,m,m+dy);g.curveTo(k,r+dy,0,r+dy);
    g.curveTo(-k,r+dy,-m,m+dy);g.curveTo(-r,k+dy,-r,dy);
    g.curveTo(-r,-k+dy,-m,-m+dy);g.curveTo(-k,-r+dy,0,-r+dy);
    g.curveTo(k,-r+dy,m,-m+dy);g.curveTo(r,-k+dy,r,dy);
    g.endFill();
}
function crestSocket(c,x,y,r){
    var g=clip(c,"crestSocketPlate",x,y);
    g.beginFill(0x180E16,85);medallionDisk(g,r+1.2,1.4);
    var light={matrixType:"box",x:-r,y:-r,w:2*r,h:2*r,r:1.12};
    g.beginGradientFill("linear",[0x90535B,0xF4C9AA,0x9A5864,0xEBC0A6,0xB7787A],[100,100,100,100,100],[0,29,130,226,255],light);
    medallionDisk(g,r,0);
    g.beginGradientFill("linear",[0x543541,0x281723,0x160F19,0x2C1922],[100,100,100,100],[0,52,174,255],light);
    medallionDisk(g,r-Math.max(1.5,r*0.021),0);
    diamond(g,0,-r,2.7,0xEAC3AD);
}

function orbit(c,x,y,r,start,end){
 c.lineStyle(1,0xB48691,67);
 for(var j=start;j<=end;j+=2){var t=j*Math.PI/180;if(j==start)c.moveTo(x+r*Math.cos(t),y+r*Math.sin(t));else c.lineTo(x+r*Math.cos(t),y+r*Math.sin(t));}c.lineStyle();
}

function footer(){
    if(displayedPage<0)return;
    if(panel.hint!=undefined)panel.hint.removeMovieClip();
    var hint=clip(panel,"hint",54*layoutX,673*layoutY);
    if(displayedPage==4){textAt(hint,controller?"方向键  选择　　 A  确认　　 Y  说明　　 B  返回":"方向键  选择　　 E / Enter  确认　　 F1  说明　　 Tab / Esc  返回",0,0,1160*layoutX,14,muted);return;}
    textAt(hint,controller?"方向键  选择　　 A  确认　　 B  返回":"方向键  选择　　 E / Enter  确认　　 Tab / Esc  返回",0,0,1000*layoutX,14,muted);
}
function SetPlatform(platform,swapButtons){controller=platform==1;footer();}
var cached={};var focusedGlow=-1;function releasedAgo(){return getTimer()-_root.releaseStamp;}
function glowTo(g,to){
 if(g==undefined)return;
 g.goal=to;
 if(g._alpha==to)return;
 g.fromAlpha=g._alpha;g.since=getTimer();
 g.onEnterFrame=function(){var f=Math.min(1,(getTimer()-this.since)/70);this._alpha=this.fromAlpha+(this.goal-this.fromAlpha)*f;if(f>=1)delete this.onEnterFrame;};
}
function setFocus(id){
 if(focusedGlow!=id)glowTo(highlights[focusedGlow],0);
 focusedGlow=id;glowTo(highlights[id],100);
}
function wire(slot,g,id){
 slot.index=id;g._alpha=0;
 slot.onRollOver=function(){_root.hovered=this.index;setFocus(this.index);};
 slot.onRollOut=function(){if(focusedGlow==this.index)setFocus(-1);};
 slot.onPress=function(){var at=getTimer();this.down=true;this._alpha=74;_root.pressID=this.index;_root.feedbackMs=getTimer()-at;if(this.travel!=undefined)this.track();};
 slot.onDragOut=function(){this._alpha=100;setFocus(-1);};
 slot.onDragOver=function(){this._alpha=74;setFocus(this.index);};
 slot.onReleaseOutside=function(){this.down=false;this._alpha=100;setFocus(-1);if(this.travel!=undefined)this.preview(this.saved);delete this.onMouseMove;};
 slot.onRelease=function(){this.down=false;this._alpha=100;if(this.travel!=undefined){_root.ratio=this.position();this.preview(_root.ratio);}delete this.onMouseMove;_root.releaseStamp=getTimer();_root.clicked=this.index;};
}

function setting(c,k,id,x,y,w,h,a,b){
    if(b==null||b==undefined||String(b)=="null")b="";
    var slot=clip(c,"setting"+c.getNextHighestDepth(),x,y);
    box(slot,0,0,w,h,k=="tab"?0x555C59:(b=="◆"?0x515852:0x414948),id==74?2:(b=="active"||b=="◆"?48:21));
    if(k=="option")box(slot,0,h-1,w,1,0xB28C9C,26);
    if(id==81){line(slot,0,0,w,0,0xB7AE99,100);line(slot,0,h-1,w,h-1,0x817C6E,100);line(slot,0,3,w,3,0x494E49,90);}

    if(k=="tab" && b=="active"){line(slot,5,h-2,w/2-6,h-2,0xBAAC92,90);line(slot,w/2+6,h-2,w-5,h-2,0xBAAC92,90);diamond(slot,w/2,h-3,3,0xDDD1B9);}
    if(id>=0){
        var glow=clip(slot,"glow",0,0);highlights[id]=glow;
        box(glow,0,0,w,h,0x75817C,30);box(glow,0,0,3,h,0xE9E6D9,100);slot.index=id;
        wire(slot,highlights[id],id);
    }
    if(k=="tab"){textAt(slot,a,8,(h-26)/2,w-16,19,b=="active"?ivory:muted,"center");return;}
    if(k=="range"){
        var parts=b.split("|");var fraction=Math.max(0,Math.min(1,Number(parts[1])));
        textAt(slot,a,12,0,w-126,16,ivory);slot.saved=fraction;slot.travel=w-24;
        slot.position=function(){return Math.max(0,Math.min(1,(this._xmouse-12)/this.travel));};
        slot.preview=function(f){if(this.indicator!=undefined)this.indicator.removeMovieClip();var d=clip(this,"indicator",0,0);
        var lo=Number(parts[2]);var hi=Number(parts[3]);var step=Number(parts[4]);var value=parts[0];
        if(step>0 && hi>lo){var v=Math.min(hi,lo+Math.round(f*(hi-lo)/step)*step);f=(v-lo)/(hi-lo);value=String(Math.round(v*100)/100);}
        textAt(d,value,w-108,0,94,16,pink,"right");box(d,12,h-11,w-24,4,0x64515D,100);box(d,12,h-11,(w-24)*f,4,pink,100);diamond(d,12+(w-24)*f,h-9,5,ivory);};
        slot.track=function(){this.preview(this.position());this.onMouseMove=function(){if(this.down)this.preview(this.position());};};
        slot.preview(fraction);
        return;
    }
    if(b=="◆"){
        box(slot,0,h-2,w,2,pink,100);textAt(slot,a,8,(h-24)/2,w-16,17,ivory,"center");return;
    }
    if(b=="开启" || b=="关闭"){
        var on=b=="开启";var bw=62;
        box(slot,w-bw-8,(h-21)/2,bw,21,on?0x654150:0x28242D,100);
        textAt(slot,a,12,(h-23)/2,w-bw-27,17,ivory);
        textAt(slot,b,w-bw-8,(h-21)/2+1,bw,15,on?0xFFD6DE:0xC4B9C2,"center");return;
    }
    if(String(b).length==7 && String(b).charAt(0)=="#"){
        var chip=clip(slot,"colorChip",w-31,(h-18)/2);
        box(chip,0,0,20,18,0xCDB8C1,100);box(chip,2,2,16,14,Number("0x"+String(b).substr(1)),100);
        textAt(slot,a,12,(h-23)/2,w-154,17,ivory);textAt(slot,b,w-142,(h-23)/2,100,16,pink,"right");return;
    }
    if(k=="disabled")slot._alpha=74;
    var split=b==""?w-24:(w>350?w*0.48:w-55);
    textAt(slot,a,11,(h-23)/2,split,17,ivory);
    if(b!="")textAt(slot,b,split+15,(h-23)/2,w-split-26,16,pink,"right");
}
function button(c,id,x,y,w,h,a,b){if(a=="关闭")a="关闭面板"; if(b==null||b==undefined||String(b)=="null")b="";
    var slot=clip(c,"button"+id,x,y);
    if(id==73){box(slot,0,0,w,h,0x292E2C,100);line(slot,0,0,w,0,0xB7AE99,100);line(slot,0,h-1,w,h-1,0x817C6E,100);line(slot,0,3,w,3,0x494E49,90);diamond(slot,18,h/2,5,0xB8AB8C);diamond(slot,18,h/2,2,0x303631);}
    else{box(slot,0,0,w,h,0x3E4645,48);line(slot,0,h-1,w,h-1,0x92968C,68);}
    var glow=clip(slot,"glow",0,0);highlights[id]=glow;
    box(glow,0,0,w,h,0xA8AFA2,33);box(glow,0,h-2,w,2,pink,100);
    if(id==73)textAt(slot,a,32,(h-24)/2,w-44,18,ivory,"center");else textAt(slot,a,14,(h-24)/2,w-61,17,ivory);textAt(slot,b,w-99,(h-24)/2,85,16,pink,"right");
    slot.index=id;wire(slot,highlights[id],id);
}
function meter(c,id,x,y,w,label,value){
    textAt(c,label,x,y,w*0.46,20,ivory);textAt(c,value,x+w*0.46,y+3,w*0.54,16,pink,"right");
    ribbon(c,x,y+39,w,16,0x24212A,100);
    var fill=clip(c,"meter"+id,x+8,y+43);meters[id]=fill;
    box(fill,0,0,w-16,8,id==0?0x9A8771:0x837283,100);
    fill.travel=w-16-42;
    var glint=clip(fill,"glint",0,1);
    for(var n=0;n<14;n++)box(glint,n*3,0,3,6,0xFFF4E9,4+3*(7-Math.abs(7-n)));
    box(fill,0,0,w-16,2,id==0?0xD7C7AE:0xB9A5B7,100);fill._xscale=0;
}
function setMeters(xp,energy,phaseXP,phaseEnergy){
    if(meters[0]!=undefined){meters[0]._xscale=xp*100;meters[0].glint._x=phaseXP*meters[0].travel;meters[0].glint._alpha=100*Math.sin(phaseXP*Math.PI);}
    if(meters[1]!=undefined){meters[1]._xscale=energy*100;meters[1].glint._x=phaseEnergy*meters[1].travel;meters[1].glint._alpha=100*Math.sin(phaseEnergy*Math.PI);}
}
function present(ops,focus,page,aspect){
    if(!(aspect>0))aspect=1280/720;
    layoutX=Math.max(1,aspect*720/1280);
    layoutY=Math.max(1,1280/(720*aspect));
    var reuse=page==4 && displayedPage==4 && backdrop.layoutAspect==aspect; if(!reuse && _root.panel!=undefined)_root.panel.removeMovieClip();
    if(_root.backdrop==undefined || backdrop.layoutAspect!=aspect){
        if(_root.backdrop!=undefined)_root.backdrop.removeMovieClip();
        var bg=clip(_root,"backdrop",0,0);bg.layoutAspect=aspect;
        // ExactFit fills the physical viewport. In this logical canvas a unit
        // is square on the display. Only the layout bounds grow with the screen.
        bg._xscale=100*stageUnits/layoutX;bg._yscale=100*stageUnits/layoutY;
        box(bg,0,0,1280*layoutX,720*layoutY,0x131617,94);
        box(bg,0,0,1280*layoutX,86*layoutY,0x191C1D,100);
        var sky=bg.attachMovie("nightSky","sky",bg.getNextHighestDepth());
        sky._x=1280*layoutX-717;sky._y=0;sky._xscale=sky._yscale=95;
        var crest=bg.attachMovie("titleCrest","crest",bg.getNextHighestDepth());
        crest._x=43*layoutX;crest._y=9*layoutY;crest._xscale=crest._yscale=76;
        line(bg,48*layoutX,86*layoutY,1232*layoutX,86*layoutY,0x8E918B,70);line(bg,48*layoutX,660*layoutY,1232*layoutX,660*layoutY,0x766273,62);
    }
    var c=reuse?_root.panel:clip(_root,"panel",0,0);var canvas=c;var fresh={};if(!reuse){cached={};focusedGlow=-1;}
    c._xscale=100*stageUnits/layoutX;c._yscale=100*stageUnits/layoutY;
    highlights=[];meters=[];displayedPage=page;
    if(page==0){
        box(c,50*layoutX,103*layoutY,388*layoutX,545*layoutY,0x2C3232,48);
        line(c,438*layoutX,115*layoutY,438*layoutX,640*layoutY,0x6A706E,49);
        line(c,846*layoutX,115*layoutY,846*layoutX,640*layoutY,0x6A706E,35);
    }else if(!reuse){box(c,38*layoutX,96*layoutY,1204*layoutX,552*layoutY,0x222729,50);}
    for(var i=0;i<ops.length;i+=8){
        var k=ops[i];var x=ops[i+1]*layoutX;var y=ops[i+2]*layoutY;var w=ops[i+3]*layoutX;var h=ops[i+4]*layoutY;
        var id=ops[i+5];var a=ops[i+6];var b=ops[i+7];
        if(page==4){var key="r"+k+"_"+x+"_"+y+"_"+id;var prev=cached[key];
        if(prev!=undefined && prev.a==a && prev.b==b && prev.w==w && prev.h==h){fresh[key]=prev;if(id>=0)highlights[id]=prev.glow;continue;}
        if(prev!=undefined)prev.mc.removeMovieClip();c=clip(canvas,"cell"+canvas.getNextHighestDepth(),0,0);}

        if(k=="header"){textAt(c,a,99*layoutX,20*layoutY,208*layoutX,33,ivory);}
        else if(k=="option"||k=="tab"||k=="disabled"||k=="range")setting(c,k,id,x,y,w,h,a,b);
        else if(k=="upgradeIcon")upgradeIcon(c,id,x,y,w,h,Number(a));
        else if(k=="purchaseSheet")purchaseSheet(c,x,y,w,h,Number(a));
        else if(k=="centerSmall")textAt(c,a,x,y,w,17,muted,"center");
        else if(k=="gainHero")textAt(c,a,x,y,w,58,0xF0C9BA,"center");
        else if(k=="rankTitle")textAt(c,a,x,y,w,35,ivory,"center");
        else if(k=="skillTrack"){box(c,x,y,w,h,0x373D3C,100);box(c,x,y,w*Number(a),h,0x929788,100);}
        else if(k=="swatch"){box(c,x,y,w,h,Number("0x"+a.substr(1)),100);textAt(c,a,x,y+h+6,w,15,ivory,"center");}
        else if(k=="title")textAt(c,a,x,y,w,33,ivory);
        else if(k=="small")textAt(c,a,x,y,w,16,muted);
        else if(k=="head"){textAt(c,a,x,y,w,22,ivory);line(c,x,y+32,x+w,y+32,0x69716F,67);line(c,x,y+32,x+32*layoutX,y+32,0xC4C1AF,96);diamond(c,x+36*layoutX,y+32,2*layoutX,0xA5A798);}
        else if(k=="row"){
            line(c,x,y+h+2,x+w,y+h+2,0x727671,32);
            var split=page==2?0.67:0.60;
            textAt(c,a,x,y,w*split-4,17,ivory);textAt(c,b,x+w*split,y,w*(1-split),17,pink,"right");
        }else if(k=="button")button(c,id,x,y,w,h,a,b);
        else if(k=="meter")meter(c,id,x,y,w,a,b);
        else if(k=="emblem" && id>0){
            var cr=Math.min(w,h)/2;var ex=x+w/2;var ey=y+h/2;crestSocket(c,ex,ey,cr+8);var emblem=c.attachMovie("rank"+id,"emblem",c.getNextHighestDepth());
            emblem._x=ex-cr;emblem._y=ey-cr;emblem._xscale=emblem._yscale=Math.min(w,h)/224*100;
        }
        if(page==4)fresh[key]={mc:c,a:a,b:b,w:w,h:h,glow:highlights[id]};
    }
    if(page==4){for(var expired in cached)if(fresh[expired]==undefined)cached[expired].mc.removeMovieClip();cached=fresh;}
    if(!reuse)footer();setFocus(focus);
}
