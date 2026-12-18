// uxLang is assigned by the language movie before this renderer executes.
// The native bridge localizes menu rows; these cues belong to the movie.
var sgStrings = [
   ["滚轮调整    Ctrl 精调    Shift 快调    右键/中键恢复 1.00","单击输入数值    滚轮调整    右键/中键恢复默认","恢复默认","关闭菜单","调整面板大小","关闭菜单音效","开启菜单音效","展开","魅魔面板"],
   ["Wheel to adjust    Ctrl for fine steps    Shift for large steps    Right/middle click to reset to 1.00","Click to type    Wheel to adjust    Right/middle click to reset","Reset","Close menu","Resize panel","Mute menu sounds","Enable menu sounds","Expand","Succubus Panel"],
   ["ホイールで調整    Ctrl で微調整    Shift で大きく調整    右/中クリックで 1.00 に戻す","クリックで数値入力    ホイールで調整    右/中クリックで初期値に戻す","初期値に戻す","メニューを閉じる","パネルのサイズ変更","メニュー音をオフ","メニュー音をオン","展開","サキュバスパネル"],
   ["滾輪調整    Ctrl 微調    Shift 快調    右鍵/中鍵還原 1.00","點擊輸入數值    滾輪調整    右鍵/中鍵還原預設值","還原預設值","關閉選單","調整面板大小","關閉選單音效","開啟選單音效","展開","魅魔面板"],
   ["휠 조절    Ctrl 미세 조절    Shift 크게 조절    우클릭/휠 클릭으로 1.00 복원","클릭하여 값 입력    휠로 조절    우클릭/휠 클릭으로 초기화","기본값 복원","메뉴 닫기","패널 크기 조절","메뉴 효과음 끄기","메뉴 효과음 켜기","펼치기","서큐버스 패널"]
][uxIndex];
var sgRailHint=[
   "滚轮调整    Ctrl 精调    Shift 快调    右键/中键复位",
   "Wheel to adjust    Ctrl for fine steps    Shift for larger steps    Right/middle click to reset",
   "ホイールで調整    Ctrl で微調整    Shift で大きく調整    右/中クリックで初期化",
   "滾輪調整    Ctrl 微調    Shift 快調    右鍵/中鍵還原",
   "휠 조절    Ctrl 미세 조절    Shift 크게 조절    우클릭/휠 클릭 초기화"
][uxIndex];
var sgGeneralKeys = [
   [["滚轮","滚动"],["↑ ↓ ← →","选择"],["Enter","确认"],["Q / E","切换标签"],["F1","说明"],["Esc","返回"]],
   [["Wheel","Scroll"],["↑ ↓ ← →","Select"],["Enter","Confirm"],["Q / E","Tabs"],["F1","Help"],["Esc","Back"]],
   [["ホイール","スクロール"],["↑ ↓ ← →","選択"],["Enter","決定"],["Q / E","タブ切替"],["F1","説明"],["Esc","戻る"]],
   [["滾輪","捲動"],["↑ ↓ ← →","選擇"],["Enter","確認"],["Q / E","切換標籤"],["F1","說明"],["Esc","返回"]],
   [["휠","스크롤"],["↑ ↓ ← →","선택"],["Enter","확인"],["Q / E","탭 전환"],["F1","도움말"],["Esc","뒤로"]]
][uxIndex];
var sgRangeKeys = [
   [["滚轮","调整"],["Ctrl","精调"],["Shift","快调"],["右键/中键","恢复默认"],["Q / E","切换标签"],["Esc","返回"]],
   [["Wheel","Adjust"],["Ctrl","Fine"],["Shift","Coarse"],["Right/middle click","Reset"],["Q / E","Tabs"],["Esc","Back"]],
   [["ホイール","調整"],["Ctrl","微調整"],["Shift","大幅調整"],["右/中クリック","初期化"],["Q / E","タブ切替"],["Esc","戻る"]],
   [["滾輪","調整"],["Ctrl","微調"],["Shift","快調"],["右鍵/中鍵","還原預設值"],["Q / E","切換標籤"],["Esc","返回"]],
   [["휠","조절"],["Ctrl","미세 조절"],["Shift","크게 조절"],["우클릭/휠 클릭","초기화"],["Q / E","탭 전환"],["Esc","뒤로"]]
][uxIndex];
function sgTitle(bg)
{
   if(uxLang=="sc" || uxLang=="tw"){
      material(bg,"sgInscription",23,0,239,77);
      return;
   }
   // Share the crest with the approved wordmark. The lettering is drawn by
   // the embedded engraved typeface with its own localized width.
   var emblem=clip(bg,"sgEmblem",23,0);
   material(emblem,"sgInscription",0,0,239,77);
   var cut=clip(bg,"sgEmblemMask",23,0);
   box(cut,0,0,80,77,0xFFFFFF,100);
   emblem.setMask(cut);
   var size=uxLang=="ja"?19:(uxLang=="ko"?22:19);
   var title=clip(bg,"sgHeading",104,0);
   var label=textAt(title,sgStrings[8],0,36-size*.64,161,size,0xFFD8E8,"center");
   line(title,7,55,70,54,0xCA416E,85);
   line(title,91,54,154,55,0xCA416E,85);
   diamond(title,80,54,5,0xE35883);
   diamond(title,80,54,3,0x7E2448);
}
