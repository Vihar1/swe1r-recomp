// Initial values of retail globals, from SWEP1RCR.EXE (standalone/tools/gen_data_c.py).
// SWR_DATA(name) marks a global defined here; the standalone loader leaves it alone.
#include "swr_data.h"

#include "Dss/sithMessage.h"
#include "Dss/sithMulti.h"
#include "Engine/rdCamera.h"
#include "Engine/rdCanvas.h"
#include "Engine/rdClip.h"
#include "Engine/rdFont.h"
#include "Engine/rdLight.h"
#include "Engine/rdMaterial.h"
#include "Engine/rdPuppet.h"
#include "Engine/rdThing.h"
#include "Engine/rdroid.h"
#include "Engine/sithRender.h"
#include "FUN.h"
#include "General/stdBmp.h"
#include "General/stdColor.h"
#include "General/stdConffile.h"
#include "General/stdEffect.h"
#include "General/stdFileUtil.h"
#include "General/stdFnames.h"
#include "General/stdHashTable.h"
#include "General/stdLinkList.h"
#include "General/stdMath.h"
#include "General/stdMemory.h"
#include "General/stdString.h"
#include "General/utils.h"
#include "Gui/swrGui.h"
#include "Main/swrControl.h"
#include "Main/swrMain.h"
#include "Main/swrMain2.h"
#include "Platform/D3D/d3d.h"
#include "Platform/a3d.h"
#include "Platform/cifr.h"
#include "Platform/cstdlib.h"
#include "Platform/smush.h"
#include "Platform/std3D.h"
#include "Platform/stdControl.h"
#include "Platform/wuRegistry.h"
#include "Primitives/rdMath.h"
#include "Primitives/rdMatrix.h"
#include "Primitives/rdModel.h"
#include "Primitives/rdParticle.h"
#include "Primitives/rdPolyLine.h"
#include "Primitives/rdPrimit2.h"
#include "Primitives/rdPrimit3.h"
#include "Primitives/rdSprite.h"
#include "Primitives/rdVector.h"
#include "Raster/rdCache.h"
#include "Raster/rdFace.h"
#include "Swr/swrAssetBuffer.h"
#include "Swr/swrCam.h"
#include "Swr/swrConfig.h"
#include "Swr/swrDisplay.h"
#include "Swr/swrEvent.h"
#include "Swr/swrLoader.h"
#include "Swr/swrModel.h"
#include "Swr/swrMultiplayer.h"
#include "Swr/swrObj.h"
#include "Swr/swrPlayerHUD.h"
#include "Swr/swrRace.h"
#include "Swr/swrRender.h"
#include "Swr/swrSound.h"
#include "Swr/swrSpline.h"
#include "Swr/swrSprite.h"
#include "Swr/swrText.h"
#include "Swr/swrUI.h"
#include "Swr/swrViewport.h"
#include "Swr/swrWeather.h"
#include "Unknown/rdMatrixStack.h"
#include "Win95/DirectX.h"
#include "Win95/Window.h"
#include "Win95/std.h"
#include "Win95/stdComm.h"
#include "Win95/stdConsole.h"
#include "Win95/stdDisplay.h"
#include "data/swr_data.h"
#include "engine_config.h"
#include "generated/globals.h"
#include "hook_addresses.h"
#include "macros.h"
#include "main.h"
#include "stdPlatform.h"
#include "swr.h"
#include "swr_data_addr.h"
#include "triage.h"
#include "types.h"
#include "types_a3d.h"
#include "types_directx.h"
#include "types_enums.h"

// 0x004b9578, 0x6268 bytes
#pragma push_macro("swrPlayerHUD_lightStreakParam")
#undef swrPlayerHUD_lightStreakParam
struct __attribute__((packed)) swr_own_swrPlayerHUD_lightStreakParam {
    float swrPlayerHUD_lightStreakParam;
    char DAT_004b957c[8];
    char DAT_004b9584[8];
    void* DAT_004b958c[4];
    char DAT_004b959c[32];
    char DAT_004b95bc[32];
    char DAT_004b95dc[32];
    char DAT_004b95fc[32];
    unsigned char DAT_004b961c[36];
    unsigned int DAT_004b9640[22];
    float DAT_004b9698;
    unsigned int DAT_004b969c[62];
    unsigned char DAT_004b9794[4];
    unsigned int DAT_004b9798[7];
    unsigned char DAT_004b97b4[4];
    unsigned int DAT_004b97b8[74];
    unsigned char DAT_004b98e0[64];
    unsigned int DAT_004b9920[69];
    unsigned char DAT_004b9a34[4];
    unsigned int DAT_004b9a38[35];
    unsigned char DAT_004b9ac4[4];
    unsigned int DAT_004b9ac8;
    unsigned char DAT_004b9acc[4];
    unsigned int DAT_004b9ad0[5];
    unsigned char DAT_004b9ae4[4];
    unsigned int DAT_004b9ae8[4];
    float DAT_004b9af8;
    unsigned int DAT_004b9afc[2];
    unsigned char DAT_004b9b04[4];
    unsigned int DAT_004b9b08[41];
    unsigned char DAT_004b9bac[4];
    unsigned int DAT_004b9bb0[4];
    unsigned char DAT_004b9bc0[64];
    unsigned int DAT_004b9c00[7];
    unsigned char DAT_004b9c1c[4];
    unsigned int DAT_004b9c20[7];
    unsigned char DAT_004b9c3c[4];
    unsigned int DAT_004b9c40[3];
    unsigned char DAT_004b9c4c[4];
    unsigned int DAT_004b9c50[3];
    unsigned char DAT_004b9c5c[4];
    unsigned int DAT_004b9c60[3];
    unsigned char DAT_004b9c6c[4];
    unsigned int DAT_004b9c70[3];
    unsigned char DAT_004b9c7c[4];
    unsigned int DAT_004b9c80[7];
    unsigned char DAT_004b9c9c[4];
    unsigned int DAT_004b9ca0[7];
    unsigned char DAT_004b9cbc[4];
    unsigned int DAT_004b9cc0[5];
    unsigned char DAT_004b9cd4[4];
    unsigned int DAT_004b9cd8;
    unsigned char DAT_004b9cdc[4];
    unsigned int DAT_004b9ce0[5];
    unsigned char DAT_004b9cf4[4];
    unsigned int DAT_004b9cf8;
    unsigned char DAT_004b9cfc[4];
    unsigned int DAT_004b9d00[5];
    unsigned char DAT_004b9d14[4];
    unsigned int DAT_004b9d18;
    unsigned char DAT_004b9d1c[4];
    unsigned int DAT_004b9d20[5];
    unsigned char DAT_004b9d34[4];
    unsigned int DAT_004b9d38;
    unsigned char DAT_004b9d3c[4];
    unsigned int DAT_004b9d40[5];
    unsigned char DAT_004b9d54[4];
    unsigned int DAT_004b9d58;
    unsigned char DAT_004b9d5c[4];
    unsigned int DAT_004b9d60[5];
    unsigned char DAT_004b9d74[4];
    unsigned int DAT_004b9d78;
    unsigned char DAT_004b9d7c[4];
    unsigned int DAT_004b9d80;
    unsigned char DAT_004b9d84[4];
    unsigned int DAT_004b9d88[3];
    unsigned char DAT_004b9d94[4];
    unsigned int DAT_004b9d98;
    unsigned char DAT_004b9d9c[4];
    unsigned int DAT_004b9da0;
    unsigned char DAT_004b9da4[4];
    unsigned int DAT_004b9da8[5];
    unsigned char DAT_004b9dbc[4];
    unsigned int DAT_004b9dc0;
    unsigned char DAT_004b9dc4[4];
    unsigned int DAT_004b9dc8[5];
    unsigned char DAT_004b9ddc[4];
    unsigned int DAT_004b9de0;
    unsigned char DAT_004b9de4[4];
    unsigned int DAT_004b9de8[5];
    unsigned char DAT_004b9dfc[4];
    unsigned int DAT_004b9e00[7];
    unsigned char DAT_004b9e1c[4];
    unsigned int DAT_004b9e20[7];
    unsigned char DAT_004b9e3c[4];
    unsigned int DAT_004b9e40[7];
    unsigned char DAT_004b9e5c[4];
    unsigned int DAT_004b9e60[7];
    unsigned char DAT_004b9e7c[4];
    unsigned int DAT_004b9e80[7];
    unsigned char DAT_004b9e9c[68];
    unsigned int DAT_004b9ee0[7];
    unsigned char DAT_004b9efc[4];
    unsigned int DAT_004b9f00[7];
    unsigned char DAT_004b9f1c[4];
    unsigned int DAT_004b9f20[7];
    unsigned char DAT_004b9f3c[4];
    unsigned int DAT_004b9f40[7];
    unsigned char DAT_004b9f5c[4];
    unsigned int DAT_004b9f60[7];
    unsigned char DAT_004b9f7c[4];
    unsigned int DAT_004b9f80[7];
    unsigned char DAT_004b9f9c[4];
    unsigned int DAT_004b9fa0[7];
    unsigned char DAT_004b9fbc[4];
    unsigned int DAT_004b9fc0[7];
    unsigned char DAT_004b9fdc[4];
    unsigned int DAT_004b9fe0[7];
    unsigned char DAT_004b9ffc[4];
    unsigned int DAT_004ba000[7];
    unsigned char DAT_004ba01c[4];
    unsigned int DAT_004ba020[7];
    unsigned char DAT_004ba03c[4];
    unsigned int DAT_004ba040[7];
    unsigned char DAT_004ba05c[4];
    unsigned int DAT_004ba060[7];
    unsigned char DAT_004ba07c[4];
    unsigned int DAT_004ba080[7];
    unsigned char DAT_004ba09c[4];
    unsigned int DAT_004ba0a0[7];
    unsigned char DAT_004ba0bc[4];
    unsigned int DAT_004ba0c0[7];
    unsigned char DAT_004ba0dc[4];
    unsigned int DAT_004ba0e0[7];
    unsigned char DAT_004ba0fc[4];
    unsigned int DAT_004ba100[4];
    float DAT_004ba110;
    unsigned int DAT_004ba114;
    unsigned char DAT_004ba118[8];
    unsigned int DAT_004ba120[6];
    unsigned char DAT_004ba138[8];
    unsigned int DAT_004ba140[6];
    unsigned char DAT_004ba158[8];
    unsigned int DAT_004ba160[6];
    unsigned char DAT_004ba178[72];
    unsigned int DAT_004ba1c0[2];
    unsigned char DAT_004ba1c8[4];
    unsigned int DAT_004ba1cc[3];
    unsigned char DAT_004ba1d8[4];
    unsigned int DAT_004ba1dc[5];
    float DAT_004ba1f0;
    unsigned int DAT_004ba1f4[92];
    unsigned char DAT_004ba364[4];
    unsigned int DAT_004ba368[7];
    unsigned char DAT_004ba384[4];
    unsigned int DAT_004ba388[7];
    unsigned char DAT_004ba3a4[4];
    unsigned int DAT_004ba3a8[7];
    unsigned char DAT_004ba3c4[4];
    unsigned int DAT_004ba3c8[7];
    unsigned char DAT_004ba3e4[4];
    float DAT_004ba3e8;
    unsigned int DAT_004ba3ec[6];
    unsigned char DAT_004ba404[4];
    unsigned int DAT_004ba408[7];
    unsigned char DAT_004ba424[4];
    unsigned int DAT_004ba428[7];
    unsigned char DAT_004ba444[4];
    unsigned int DAT_004ba448;
    unsigned char DAT_004ba44c[4];
    unsigned int DAT_004ba450[4];
    unsigned char DAT_004ba460[8];
    unsigned int DAT_004ba468[2];
    unsigned char DAT_004ba470[8];
    unsigned int DAT_004ba478;
    unsigned char DAT_004ba47c[12];
    unsigned int DAT_004ba488[2];
    unsigned char DAT_004ba490[24];
    unsigned int DAT_004ba4a8[2];
    unsigned char DAT_004ba4b0[368];
    float DAT_004ba620;
    char DAT_004ba624[4];
    float DAT_004ba628;
    unsigned int DAT_004ba62c;
    float DAT_004ba630;
    unsigned int DAT_004ba634[25];
    float DAT_004ba698;
    unsigned int DAT_004ba69c[59];
    float DAT_004ba788;
    unsigned int DAT_004ba78c[6];
    unsigned char DAT_004ba7a4[4];
    unsigned int DAT_004ba7a8[7];
    unsigned char DAT_004ba7c4[4];
    unsigned int DAT_004ba7c8[7];
    unsigned char DAT_004ba7e4[4];
    unsigned int DAT_004ba7e8[7];
    unsigned char DAT_004ba804[4];
    unsigned int DAT_004ba808[5];
    unsigned char DAT_004ba81c[4];
    unsigned int DAT_004ba820;
    unsigned char DAT_004ba824[4];
    unsigned int DAT_004ba828[5];
    unsigned char DAT_004ba83c[4];
    unsigned int DAT_004ba840;
    unsigned char DAT_004ba844[4];
    unsigned int DAT_004ba848[7];
    unsigned char DAT_004ba864[4];
    unsigned int DAT_004ba868[7];
    unsigned char DAT_004ba884[4];
    unsigned int DAT_004ba888[3];
    unsigned char DAT_004ba894[4];
    unsigned int DAT_004ba898[3];
    unsigned char DAT_004ba8a4[4];
    unsigned int DAT_004ba8a8;
    unsigned char DAT_004ba8ac[4];
    unsigned int DAT_004ba8b0;
    unsigned char DAT_004ba8b4[4];
    unsigned int DAT_004ba8b8[2];
    unsigned char DAT_004ba8c0[8];
    unsigned int DAT_004ba8c8;
    unsigned char DAT_004ba8cc[84];
    float DAT_004ba920;
    unsigned int DAT_004ba924[2];
    float DAT_004ba92c;
    unsigned int DAT_004ba930[3];
    unsigned char DAT_004ba93c[4];
    unsigned int DAT_004ba940[7];
    unsigned char DAT_004ba95c[4];
    unsigned int DAT_004ba960[7];
    unsigned char DAT_004ba97c[4];
    unsigned int DAT_004ba980[7];
    unsigned char DAT_004ba99c[4];
    unsigned int DAT_004ba9a0[7];
    unsigned char DAT_004ba9bc[4];
    unsigned int DAT_004ba9c0[7];
    unsigned char DAT_004ba9dc[4];
    unsigned int DAT_004ba9e0[7];
    unsigned char DAT_004ba9fc[4];
    unsigned int DAT_004baa00[7];
    unsigned char DAT_004baa1c[4];
    float DAT_004baa20;
    unsigned int DAT_004baa24[6];
    unsigned char DAT_004baa3c[4];
    unsigned int DAT_004baa40[7];
    unsigned char DAT_004baa5c[4];
    unsigned int DAT_004baa60[7];
    unsigned char DAT_004baa7c[4];
    unsigned int DAT_004baa80[6];
    unsigned char DAT_004baa98[8];
    unsigned int DAT_004baaa0[6];
    unsigned char DAT_004baab8[8];
    unsigned int DAT_004baac0[6];
    unsigned char DAT_004baad8[8];
    unsigned int DAT_004baae0[2];
    unsigned char DAT_004baae8[4];
    unsigned int DAT_004baaec[3];
    unsigned char DAT_004baaf8[8];
    unsigned int DAT_004bab00[2];
    unsigned char DAT_004bab08[4];
    unsigned int DAT_004bab0c[3];
    unsigned char DAT_004bab18[8];
    unsigned int DAT_004bab20[2];
    unsigned char DAT_004bab28[4];
    unsigned int DAT_004bab2c[3];
    unsigned char DAT_004bab38[8];
    unsigned int DAT_004bab40[2];
    unsigned char DAT_004bab48[4];
    unsigned int DAT_004bab4c[3];
    unsigned char DAT_004bab58[8];
    unsigned int DAT_004bab60[2];
    unsigned char DAT_004bab68[4];
    unsigned int DAT_004bab6c[3];
    unsigned char DAT_004bab78[8];
    unsigned int DAT_004bab80[6];
    unsigned char DAT_004bab98[8];
    unsigned int DAT_004baba0[6];
    unsigned char DAT_004babb8[96];
    unsigned int DAT_004bac18;
    unsigned char DAT_004bac1c[24];
    unsigned int DAT_004bac34[2];
    unsigned char DAT_004bac3c[24];
    unsigned int DAT_004bac54[2];
    unsigned char DAT_004bac5c[24];
    unsigned int DAT_004bac74[2];
    unsigned char DAT_004bac7c[20];
    unsigned int DAT_004bac90[3];
    unsigned char DAT_004bac9c[20];
    unsigned int DAT_004bacb0[3];
    unsigned char DAT_004bacbc[20];
    unsigned int DAT_004bacd0[3];
    unsigned char DAT_004bacdc[4];
    unsigned int DAT_004bace0[3];
    unsigned char DAT_004bacec[4];
    unsigned int DAT_004bacf0;
    unsigned char DAT_004bacf4[4];
    unsigned int DAT_004bacf8;
    unsigned char DAT_004bacfc[4];
    unsigned int DAT_004bad00[5];
    unsigned char DAT_004bad14[4];
    unsigned int DAT_004bad18;
    unsigned char DAT_004bad1c[4];
    unsigned int DAT_004bad20[7];
    unsigned char DAT_004bad3c[4];
    unsigned int DAT_004bad40[7];
    unsigned char DAT_004bad5c[4];
    unsigned int DAT_004bad60[7];
    unsigned char DAT_004bad7c[12];
    unsigned int DAT_004bad88[5];
    unsigned char DAT_004bad9c[12];
    unsigned int DAT_004bada8[5];
    unsigned char DAT_004badbc[12];
    unsigned int DAT_004badc8[5];
    unsigned char DAT_004baddc[16];
    unsigned int DAT_004badec[3];
    unsigned char DAT_004badf8[8];
    unsigned int DAT_004bae00;
    float DAT_004bae04;
    unsigned char DAT_004bae08[4];
    unsigned int DAT_004bae0c[3];
    unsigned char DAT_004bae18[8];
    unsigned int DAT_004bae20[2];
    unsigned char DAT_004bae28[12];
    unsigned int DAT_004bae34;
    unsigned char DAT_004bae38[8];
    unsigned int DAT_004bae40[2];
    unsigned char DAT_004bae48[12];
    float DAT_004bae54;
    unsigned char DAT_004bae58[8];
    unsigned int DAT_004bae60[2];
    unsigned char DAT_004bae68[12];
    unsigned int DAT_004bae74;
    unsigned char DAT_004bae78[8];
    unsigned int DAT_004bae80[2];
    unsigned char DAT_004bae88[12];
    unsigned int DAT_004bae94;
    unsigned char DAT_004bae98[12];
    unsigned int DAT_004baea4;
    unsigned char DAT_004baea8[28];
    unsigned int DAT_004baec4;
    unsigned char DAT_004baec8[28];
    unsigned int DAT_004baee4;
    unsigned char DAT_004baee8[72];
    unsigned int DAT_004baf30[2];
    unsigned char DAT_004baf38[12];
    unsigned int DAT_004baf44;
    unsigned char DAT_004baf48[4];
    unsigned int DAT_004baf4c[3];
    unsigned char DAT_004baf58[12];
    unsigned int DAT_004baf64;
    unsigned char DAT_004baf68[4];
    unsigned int DAT_004baf6c[3];
    unsigned char DAT_004baf78[12];
    unsigned int DAT_004baf84;
    unsigned char DAT_004baf88[4];
    unsigned int DAT_004baf8c[3];
    unsigned char DAT_004baf98[192];
    unsigned int DAT_004bb058[2];
    unsigned char DAT_004bb060[24];
    unsigned int DAT_004bb078;
    unsigned char DAT_004bb07c[28];
    unsigned int DAT_004bb098;
    unsigned char DAT_004bb09c[16];
    unsigned int DAT_004bb0ac;
    unsigned char DAT_004bb0b0[8];
    unsigned int DAT_004bb0b8;
    unsigned char DAT_004bb0bc[8];
    unsigned int DAT_004bb0c4;
    unsigned char DAT_004bb0c8[4];
    unsigned int DAT_004bb0cc;
    unsigned char DAT_004bb0d0[8];
    unsigned int DAT_004bb0d8;
    unsigned char DAT_004bb0dc[4];
    unsigned int DAT_004bb0e0[4];
    unsigned char DAT_004bb0f0[8];
    unsigned int DAT_004bb0f8;
    unsigned char DAT_004bb0fc[28];
    unsigned int DAT_004bb118;
    unsigned char DAT_004bb11c[48];
    unsigned int DAT_004bb14c[5];
    unsigned char DAT_004bb160[4];
    unsigned int DAT_004bb164[7];
    unsigned char DAT_004bb180[4];
    unsigned int DAT_004bb184[4];
    unsigned char DAT_004bb194[4];
    unsigned int DAT_004bb198[2];
    unsigned char DAT_004bb1a0[4];
    unsigned int DAT_004bb1a4[4];
    unsigned char DAT_004bb1b4[4];
    unsigned int DAT_004bb1b8[2];
    unsigned char DAT_004bb1c0[4];
    unsigned int DAT_004bb1c4[4];
    unsigned char DAT_004bb1d4[4];
    unsigned int DAT_004bb1d8[2];
    unsigned char DAT_004bb1e0[4];
    unsigned int DAT_004bb1e4[4];
    unsigned char DAT_004bb1f4[4];
    unsigned int DAT_004bb1f8[2];
    unsigned char DAT_004bb200[4];
    unsigned int DAT_004bb204[4];
    unsigned char DAT_004bb214[4];
    unsigned int DAT_004bb218[2];
    unsigned char DAT_004bb220[4];
    unsigned int DAT_004bb224[4];
    unsigned char DAT_004bb234[4];
    unsigned int DAT_004bb238[2];
    unsigned char DAT_004bb240[4];
    unsigned int DAT_004bb244[4];
    unsigned char DAT_004bb254[4];
    unsigned int DAT_004bb258[2];
    unsigned char DAT_004bb260[4];
    unsigned int DAT_004bb264[4];
    unsigned char DAT_004bb274[4];
    unsigned int DAT_004bb278[7];
    unsigned char DAT_004bb294[4];
    unsigned int DAT_004bb298[25];
    unsigned char DAT_004bb2fc[4];
    unsigned int DAT_004bb300[7];
    unsigned char DAT_004bb31c[4];
    unsigned int DAT_004bb320[3];
    unsigned char DAT_004bb32c[20];
    unsigned int DAT_004bb340[3];
    unsigned char DAT_004bb34c[20];
    unsigned int DAT_004bb360[3];
    unsigned char DAT_004bb36c[20];
    unsigned int DAT_004bb380[3];
    unsigned char DAT_004bb38c[20];
    unsigned int DAT_004bb3a0[3];
    unsigned char DAT_004bb3ac[4];
    unsigned int DAT_004bb3b0[3];
    unsigned char DAT_004bb3bc[4];
    unsigned int DAT_004bb3c0[3];
    unsigned char DAT_004bb3cc[4];
    unsigned int DAT_004bb3d0[3];
    unsigned char DAT_004bb3dc[4];
    unsigned int DAT_004bb3e0[2];
    unsigned char DAT_004bb3e8[8];
    unsigned int DAT_004bb3f0[3];
    unsigned char DAT_004bb3fc[20];
    unsigned int DAT_004bb410[3];
    unsigned char DAT_004bb41c[20];
    unsigned int DAT_004bb430[3];
    unsigned char DAT_004bb43c[20];
    unsigned int DAT_004bb450[3];
    unsigned char DAT_004bb45c[20];
    unsigned int DAT_004bb470[3];
    unsigned char DAT_004bb47c[20];
    unsigned int DAT_004bb490[3];
    unsigned char DAT_004bb49c[20];
    unsigned int DAT_004bb4b0[3];
    unsigned char DAT_004bb4bc[20];
    unsigned int DAT_004bb4d0[3];
    unsigned char DAT_004bb4dc[388];
    unsigned int DAT_004bb660[6];
    float DAT_004bb678;
    unsigned int DAT_004bb67c[67];
    float DAT_004bb788;
    unsigned int DAT_004bb78c[4];
    unsigned char DAT_004bb79c[4];
    unsigned int DAT_004bb7a0[7];
    unsigned char DAT_004bb7bc[4];
    unsigned int DAT_004bb7c0[7];
    unsigned char DAT_004bb7dc[64];
    unsigned int DAT_004bb81c[5];
    float DAT_004bb830;
    unsigned char DAT_004bb834[8];
    unsigned int DAT_004bb83c[7];
    unsigned char DAT_004bb858[4];
    unsigned int DAT_004bb85c[7];
    unsigned char DAT_004bb878[4];
    unsigned int DAT_004bb87c[7];
    unsigned char DAT_004bb898[4];
    unsigned int DAT_004bb89c[7];
    unsigned char DAT_004bb8b8[4];
    unsigned int DAT_004bb8bc[7];
    unsigned char DAT_004bb8d8[4];
    unsigned int DAT_004bb8dc[7];
    unsigned char DAT_004bb8f8[4];
    unsigned int DAT_004bb8fc[6];
    unsigned char DAT_004bb914[8];
    unsigned int DAT_004bb91c[6];
    unsigned char DAT_004bb934[8];
    unsigned int DAT_004bb93c[18];
    float DAT_004bb984;
    unsigned int DAT_004bb988[6];
    unsigned char DAT_004bb9a0[24];
    unsigned int DAT_004bb9b8[2];
    unsigned char DAT_004bb9c0[24];
    unsigned int DAT_004bb9d8;
    unsigned char DAT_004bb9dc[4];
    unsigned int DAT_004bb9e0[7];
    unsigned char DAT_004bb9fc[4];
    unsigned int DAT_004bba00[7];
    unsigned char DAT_004bba1c[4];
    unsigned int DAT_004bba20[7];
    unsigned char DAT_004bba3c[4];
    unsigned int DAT_004bba40[7];
    unsigned char DAT_004bba5c[4];
    unsigned int DAT_004bba60[7];
    unsigned char DAT_004bba7c[4];
    unsigned int DAT_004bba80[7];
    unsigned char DAT_004bba9c[4];
    unsigned int DAT_004bbaa0[7];
    unsigned char DAT_004bbabc[4];
    unsigned int DAT_004bbac0[3];
    unsigned char DAT_004bbacc[4];
    unsigned int DAT_004bbad0[3];
    unsigned char DAT_004bbadc[4];
    unsigned int DAT_004bbae0[7];
    unsigned char DAT_004bbafc[4];
    unsigned int DAT_004bbb00[7];
    unsigned char DAT_004bbb1c[4];
    unsigned int DAT_004bbb20[7];
    unsigned char DAT_004bbb3c[4];
    unsigned int DAT_004bbb40[7];
    unsigned char DAT_004bbb5c[4];
    unsigned int DAT_004bbb60;
    unsigned char DAT_004bbb64[4];
    unsigned int DAT_004bbb68[5];
    unsigned char DAT_004bbb7c[4];
    unsigned int DAT_004bbb80;
    unsigned char DAT_004bbb84[4];
    unsigned int DAT_004bbb88[5];
    unsigned char DAT_004bbb9c[4];
    unsigned int DAT_004bbba0[7];
    unsigned char DAT_004bbbbc[4];
    unsigned int DAT_004bbbc0[7];
    unsigned char DAT_004bbbdc[4];
    unsigned int DAT_004bbbe0[7];
    unsigned char DAT_004bbbfc[4];
    unsigned int DAT_004bbc00[7];
    unsigned char DAT_004bbc1c[4];
    unsigned int DAT_004bbc20[6];
    unsigned char DAT_004bbc38[8];
    unsigned int DAT_004bbc40[6];
    unsigned char DAT_004bbc58[8];
    unsigned int DAT_004bbc60[6];
    unsigned char DAT_004bbc78[72];
    unsigned int DAT_004bbcc0[7];
    unsigned char DAT_004bbcdc[4];
    unsigned int DAT_004bbce0[7];
    unsigned char DAT_004bbcfc[4];
    unsigned int DAT_004bbd00[7];
    unsigned char DAT_004bbd1c[4];
    unsigned int DAT_004bbd20[7];
    unsigned char DAT_004bbd3c[4];
    unsigned int DAT_004bbd40[7];
    unsigned char DAT_004bbd5c[4];
    unsigned int DAT_004bbd60[7];
    unsigned char DAT_004bbd7c[4];
    unsigned int DAT_004bbd80[3];
    unsigned char DAT_004bbd8c[4];
    unsigned int DAT_004bbd90[3];
    unsigned char DAT_004bbd9c[4];
    unsigned int DAT_004bbda0[3];
    unsigned char DAT_004bbdac[4];
    unsigned int DAT_004bbdb0;
    float DAT_004bbdb4;
    unsigned int DAT_004bbdb8;
    unsigned char DAT_004bbdbc[4];
    unsigned int DAT_004bbdc0[7];
    unsigned char DAT_004bbddc[4];
    unsigned int DAT_004bbde0[7];
    unsigned char DAT_004bbdfc[4];
    unsigned int DAT_004bbe00[7];
    unsigned char DAT_004bbe1c[8];
    unsigned int DAT_004bbe24[6];
    unsigned char DAT_004bbe3c[4];
    unsigned int DAT_004bbe40[7];
    unsigned char DAT_004bbe5c[4];
    unsigned int DAT_004bbe60[7];
    unsigned char DAT_004bbe7c[4];
    float DAT_004bbe80;
    unsigned int DAT_004bbe84[6];
    unsigned char DAT_004bbe9c[4];
    unsigned int DAT_004bbea0[3];
    float DAT_004bbeac;
    unsigned int DAT_004bbeb0[3];
    unsigned char DAT_004bbebc[4];
    unsigned int DAT_004bbec0[7];
    unsigned char DAT_004bbedc[4];
    unsigned int DAT_004bbee0[7];
    unsigned char DAT_004bbefc[4];
    unsigned int DAT_004bbf00[7];
    unsigned char DAT_004bbf1c[4];
    unsigned int DAT_004bbf20[7];
    unsigned char DAT_004bbf3c[4];
    unsigned int DAT_004bbf40[6];
    unsigned char DAT_004bbf58[8];
    unsigned int DAT_004bbf60;
    unsigned char DAT_004bbf64[4];
    unsigned int DAT_004bbf68;
    unsigned char DAT_004bbf6c[8];
    unsigned int DAT_004bbf74;
    unsigned char DAT_004bbf78[40];
    unsigned int DAT_004bbfa0[4];
    unsigned char DAT_004bbfb0[16];
    unsigned int DAT_004bbfc0[4];
    unsigned char DAT_004bbfd0[16];
    unsigned int DAT_004bbfe0[4];
    unsigned char DAT_004bbff0[16];
    unsigned int DAT_004bc000[4];
    unsigned char DAT_004bc010[16];
    unsigned int DAT_004bc020[4];
    unsigned char DAT_004bc030[16];
    unsigned int DAT_004bc040[4];
    unsigned char DAT_004bc050[16];
    unsigned int DAT_004bc060[4];
    unsigned char DAT_004bc070[16];
    unsigned int DAT_004bc080[5];
    unsigned char DAT_004bc094[12];
    unsigned int DAT_004bc0a0[5];
    unsigned char DAT_004bc0b4[12];
    unsigned int DAT_004bc0c0[5];
    unsigned char DAT_004bc0d4[12];
    unsigned int DAT_004bc0e0[5];
    unsigned char DAT_004bc0f4[12];
    unsigned int DAT_004bc100[5];
    unsigned char DAT_004bc114[12];
    unsigned int DAT_004bc120[4];
    unsigned char DAT_004bc130[16];
    unsigned int DAT_004bc140[4];
    unsigned char DAT_004bc150[16];
    unsigned int DAT_004bc160[4];
    unsigned char DAT_004bc170[16];
    unsigned int DAT_004bc180[4];
    unsigned char DAT_004bc190[16];
    unsigned int DAT_004bc1a0[5];
    unsigned char DAT_004bc1b4[12];
    unsigned int DAT_004bc1c0[5];
    unsigned char DAT_004bc1d4[12];
    unsigned int DAT_004bc1e0[5];
    unsigned char DAT_004bc1f4[12];
    unsigned int DAT_004bc200[5];
    unsigned char DAT_004bc214[12];
    unsigned int DAT_004bc220[5];
    unsigned char DAT_004bc234[12];
    unsigned int DAT_004bc240;
    unsigned char DAT_004bc244[4];
    unsigned int DAT_004bc248;
    unsigned char DAT_004bc24c[1012];
    unsigned int DAT_004bc640[23];
    unsigned char DAT_004bc69c[4];
    unsigned int DAT_004bc6a0[3];
    float DAT_004bc6ac;
    unsigned int DAT_004bc6b0[11];
    unsigned char DAT_004bc6dc[4];
    unsigned int DAT_004bc6e0;
    float DAT_004bc6e4;
    unsigned int DAT_004bc6e8[5];
    unsigned char DAT_004bc6fc[4];
    unsigned int DAT_004bc700[7];
    unsigned char DAT_004bc71c[100];
    unsigned int DAT_004bc780[5];
    float DAT_004bc794;
    unsigned int DAT_004bc798[50];
    unsigned char DAT_004bc860[96];
    unsigned int DAT_004bc8c0[3];
    char DAT_004bc8cc[4];
    unsigned int DAT_004bc8d0;
    float DAT_004bc8d4;
    unsigned int DAT_004bc8d8;
    char DAT_004bc8dc[4];
    unsigned int DAT_004bc8e0[48];
    unsigned char DAT_004bc9a0[16];
    unsigned int DAT_004bc9b0[2];
    unsigned char DAT_004bc9b8[72];
    unsigned int DAT_004bca00[56];
    unsigned char DAT_004bcae0[96];
    unsigned int DAT_004bcb40;
    unsigned char DAT_004bcb44[8];
    float DAT_004bcb4c;
    unsigned int DAT_004bcb50[3];
    unsigned char DAT_004bcb5c[4];
    unsigned int DAT_004bcb60;
    unsigned char DAT_004bcb64[8];
    unsigned int DAT_004bcb6c[4];
    unsigned char DAT_004bcb7c[4];
    unsigned int DAT_004bcb80[7];
    unsigned char DAT_004bcb9c[4];
    unsigned int DAT_004bcba0[7];
    unsigned char DAT_004bcbbc[4];
    unsigned int DAT_004bcbc0[7];
    unsigned char DAT_004bcbdc[4];
    float DAT_004bcbe0;
    unsigned int DAT_004bcbe4[3];
    float DAT_004bcbf0;
    unsigned int DAT_004bcbf4[11];
    unsigned char DAT_004bcc20[96];
    unsigned int DAT_004bcc80[2];
    float DAT_004bcc88[2];
    unsigned int DAT_004bcc90[52];
    unsigned char DAT_004bcd60[96];
    unsigned int DAT_004bcdc0;
    unsigned char DAT_004bcdc4[28];
    unsigned int DAT_004bcde0[6];
    unsigned char DAT_004bcdf8[8];
    unsigned int DAT_004bce00[6];
    unsigned char DAT_004bce18[8];
    unsigned int DAT_004bce20[6];
    unsigned char DAT_004bce38[8];
    unsigned int DAT_004bce40;
    unsigned char DAT_004bce44[12];
    unsigned int DAT_004bce50[2];
    unsigned char DAT_004bce58[8];
    unsigned int DAT_004bce60[6];
    unsigned char DAT_004bce78[8];
    unsigned int DAT_004bce80;
    unsigned char DAT_004bce84[124];
    unsigned int DAT_004bcf00[5];
    unsigned char DAT_004bcf14[12];
    unsigned int DAT_004bcf20[7];
    unsigned char DAT_004bcf3c[392];
    float DAT_004bd0c4;
    unsigned int DAT_004bd0c8[5];
    unsigned char DAT_004bd0dc[8];
    unsigned int DAT_004bd0e4[6];
    unsigned char DAT_004bd0fc[8];
    unsigned int DAT_004bd104[7];
    unsigned char DAT_004bd120[4];
    unsigned int DAT_004bd124[7];
    unsigned char DAT_004bd140[4];
    unsigned int DAT_004bd144[7];
    unsigned char DAT_004bd160[4];
    unsigned int DAT_004bd164[17];
    unsigned char DAT_004bd1a8[4];
    unsigned int DAT_004bd1ac[6];
    float DAT_004bd1c4;
    unsigned char DAT_004bd1c8[4];
    unsigned int DAT_004bd1cc[3];
    unsigned char DAT_004bd1d8[4];
    unsigned int DAT_004bd1dc;
    unsigned char DAT_004bd1e0[1120];
    unsigned int DAT_004bd640[21];
    float DAT_004bd694;
    unsigned int DAT_004bd698[18];
    char DAT_004bd6e0[4];
    unsigned int DAT_004bd6e4[7];
    unsigned char DAT_004bd700[96];
    unsigned int DAT_004bd760[33];
    float DAT_004bd7e4;
    unsigned int DAT_004bd7e8[14];
    unsigned char DAT_004bd820[8];
    unsigned int DAT_004bd828[2];
    unsigned char DAT_004bd830[124];
    unsigned int DAT_004bd8ac[4];
    unsigned char DAT_004bd8bc[16];
    unsigned int DAT_004bd8cc[7];
    unsigned char DAT_004bd8e8[4];
    unsigned int DAT_004bd8ec[13];
    unsigned char DAT_004bd920[8];
    unsigned int DAT_004bd928;
    unsigned char DAT_004bd92c[8];
    unsigned int DAT_004bd934[5];
    unsigned char DAT_004bd948[4];
    unsigned int DAT_004bd94c[5];
    unsigned char DAT_004bd960[4];
    unsigned int DAT_004bd964;
    unsigned char DAT_004bd968[16];
    unsigned int DAT_004bd978;
    unsigned char DAT_004bd97c[68];
    unsigned int DAT_004bd9c0[48];
    unsigned char DAT_004bda80[96];
    unsigned int DAT_004bdae0[6];
    unsigned char DAT_004bdaf8[8];
    unsigned int DAT_004bdb00[6];
    unsigned char DAT_004bdb18[8];
    unsigned int DAT_004bdb20[6];
    unsigned char DAT_004bdb38[8];
    unsigned int DAT_004bdb40[6];
    unsigned char DAT_004bdb58[8];
    unsigned int DAT_004bdb60[6];
    unsigned char DAT_004bdb78[8];
    float DAT_004bdb80;
    unsigned int DAT_004bdb84[5];
    unsigned char DAT_004bdb98[136];
    unsigned int DAT_004bdc20[7];
    unsigned char DAT_004bdc3c[4];
    unsigned int DAT_004bdc40[7];
    unsigned char DAT_004bdc5c[4];
    unsigned int DAT_004bdc60[7];
    unsigned char DAT_004bdc7c[4];
    unsigned int DAT_004bdc80[7];
    unsigned char DAT_004bdc9c[4];
    unsigned int DAT_004bdca0[7];
    unsigned char DAT_004bdcbc[144];
    unsigned int DAT_004bdd4c[2];
    unsigned char DAT_004bdd54[12];
    unsigned int DAT_004bdd60[7];
    unsigned char DAT_004bdd7c[4];
    unsigned int DAT_004bdd80[5];
    char DAT_004bdd94[4];
    unsigned int DAT_004bdd98;
    unsigned char DAT_004bdd9c[4];
    unsigned int DAT_004bdda0[7];
    unsigned char DAT_004bddbc[4];
    unsigned int DAT_004bddc0[7];
    unsigned char DAT_004bdddc[4];
    unsigned int DAT_004bdde0[3];
    unsigned char DAT_004bddec[4];
    unsigned int DAT_004bddf0[3];
    unsigned char DAT_004bddfc[20];
    unsigned int DAT_004bde10[3];
    unsigned char DAT_004bde1c[20];
    unsigned int DAT_004bde30;
    char DAT_004bde34[4];
    unsigned int DAT_004bde38;
    unsigned char DAT_004bde3c[20];
    unsigned int DAT_004bde50[3];
    unsigned char DAT_004bde5c[68];
    unsigned int DAT_004bdea0[5];
    unsigned char DAT_004bdeb4[12];
    unsigned int DAT_004bdec0[5];
    unsigned char DAT_004bded4[12];
    unsigned int DAT_004bdee0[5];
    unsigned char DAT_004bdef4[20];
    unsigned int DAT_004bdf08[3];
    unsigned char DAT_004bdf14[12];
    unsigned int DAT_004bdf20[5];
    unsigned char DAT_004bdf34[172];
    unsigned int DAT_004bdfe0[4];
    unsigned char DAT_004bdff0[16];
    unsigned int DAT_004be000[5];
    unsigned char DAT_004be014[36];
    unsigned int DAT_004be038;
    unsigned char DAT_004be03c[28];
    unsigned int DAT_004be058[2];
    unsigned char DAT_004be060[24];
    unsigned int DAT_004be078[2];
    unsigned char DAT_004be080[24];
    float DAT_004be098;
    unsigned int DAT_004be09c;
    unsigned char DAT_004be0a0[24];
    unsigned int DAT_004be0b8[2];
    unsigned char DAT_004be0c0[24];
    unsigned int DAT_004be0d8[2];
    unsigned char DAT_004be0e0[20];
    unsigned int DAT_004be0f4[2];
    unsigned char DAT_004be0fc[24];
    unsigned int DAT_004be114[2];
    unsigned char DAT_004be11c[24];
    unsigned int DAT_004be134;
    unsigned char DAT_004be138[1256];
    unsigned int DAT_004be620;
    unsigned char DAT_004be624[4];
    unsigned int DAT_004be628[3];
    unsigned char DAT_004be634[4];
    unsigned int DAT_004be638[7];
    unsigned char DAT_004be654[4];
    unsigned int DAT_004be658[2];
    unsigned char DAT_004be660[8];
    unsigned int DAT_004be668[3];
    unsigned char DAT_004be674[4];
    unsigned int DAT_004be678[3];
    unsigned char DAT_004be684[4];
    unsigned int DAT_004be688[7];
    unsigned char DAT_004be6a4[4];
    unsigned int DAT_004be6a8[3];
    unsigned char DAT_004be6b4[4];
    unsigned int DAT_004be6b8[7];
    unsigned char DAT_004be6d4[4];
    unsigned int DAT_004be6d8[20];
    char* DAT_004be728;
    unsigned int DAT_004be72c[50];
    unsigned char DAT_004be7f4[4];
    unsigned int DAT_004be7f8[11];
    unsigned char DAT_004be824[4];
    unsigned int DAT_004be828[107];
    unsigned char DAT_004be9d4[4];
    unsigned int DAT_004be9d8[3];
    unsigned char DAT_004be9e4[4];
    unsigned int DAT_004be9e8[3];
    unsigned char DAT_004be9f4[4];
    unsigned int DAT_004be9f8[3];
    unsigned char DAT_004bea04[4];
    unsigned int DAT_004bea08[3];
    unsigned char DAT_004bea14[4];
    unsigned int DAT_004bea18[51];
    unsigned char DAT_004beae4[4];
    unsigned int DAT_004beae8[3];
    unsigned char DAT_004beaf4[4];
    unsigned int DAT_004beaf8[3];
    unsigned char DAT_004beb04[4];
    unsigned int DAT_004beb08[3];
    unsigned char DAT_004beb14[4];
    unsigned int DAT_004beb18[2];
    unsigned char DAT_004beb20[8];
    unsigned int DAT_004beb28[3];
    unsigned char DAT_004beb34[4];
    unsigned int DAT_004beb38[3];
    unsigned char DAT_004beb44[4];
    unsigned int DAT_004beb48[7];
    unsigned char DAT_004beb64[4];
    unsigned int DAT_004beb68[3];
    unsigned char DAT_004beb74[4];
    unsigned int DAT_004beb78[7];
    unsigned char DAT_004beb94[4];
    unsigned int DAT_004beb98[7];
    unsigned char DAT_004bebb4[4];
    unsigned int DAT_004bebb8[7];
    unsigned char DAT_004bebd4[4];
    unsigned int DAT_004bebd8[4];
    char* DAT_004bebe8;
    unsigned int DAT_004bebec[42];
    unsigned char DAT_004bec94[4];
    unsigned int DAT_004bec98[3];
    unsigned char DAT_004beca4[4];
    unsigned int DAT_004beca8[3];
    unsigned char DAT_004becb4[4];
    unsigned int DAT_004becb8[3];
    unsigned char DAT_004becc4[4];
    unsigned int DAT_004becc8[2];
    unsigned char DAT_004becd0[8];
    unsigned int DAT_004becd8[3];
    unsigned char DAT_004bece4[4];
    unsigned int DAT_004bece8[3];
    unsigned char DAT_004becf4[4];
    unsigned int DAT_004becf8[7];
    unsigned char DAT_004bed14[4];
    unsigned int DAT_004bed18[3];
    unsigned char DAT_004bed24[4];
    unsigned int DAT_004bed28[7];
    unsigned char DAT_004bed44[4];
    unsigned int DAT_004bed48[7];
    unsigned char DAT_004bed64[4];
    unsigned int DAT_004bed68[11];
    unsigned char DAT_004bed94[4];
    unsigned int DAT_004bed98[7];
    unsigned char DAT_004bedb4[4];
    unsigned int DAT_004bedb8[3];
    unsigned char DAT_004bedc4[4];
    unsigned int DAT_004bedc8[3];
    unsigned char DAT_004bedd4[4];
    unsigned int DAT_004bedd8[3];
    unsigned char DAT_004bede4[4];
    unsigned int DAT_004bede8[3];
    unsigned char DAT_004bedf4[4];
    unsigned int DAT_004bedf8[7];
    unsigned char DAT_004bee14[4];
    unsigned int DAT_004bee18[3];
    unsigned char DAT_004bee24[4];
    unsigned int DAT_004bee28[7];
    unsigned char DAT_004bee44[4];
    unsigned int DAT_004bee48[3];
    unsigned char DAT_004bee54[4];
    unsigned int DAT_004bee58[3];
    unsigned char DAT_004bee64[4];
    unsigned int DAT_004bee68[3];
    unsigned char DAT_004bee74[4];
    unsigned int DAT_004bee78[2];
    unsigned char DAT_004bee80[8];
    unsigned int DAT_004bee88[3];
    unsigned char DAT_004bee94[4];
    unsigned int DAT_004bee98[3];
    unsigned char DAT_004beea4[4];
    unsigned int DAT_004beea8[3];
    unsigned char DAT_004beeb4[4];
    unsigned int DAT_004beeb8[3];
    unsigned char DAT_004beec4[4];
    unsigned int DAT_004beec8[3];
    unsigned char DAT_004beed4[4];
    unsigned int DAT_004beed8[27];
    unsigned char DAT_004bef44[4];
    unsigned int DAT_004bef48[7];
    unsigned char DAT_004bef64[4];
    unsigned int DAT_004bef68[3];
    unsigned char DAT_004bef74[4];
    unsigned int DAT_004bef78[3];
    unsigned char DAT_004bef84[4];
    unsigned int DAT_004bef88[3];
    unsigned char DAT_004bef94[4];
    unsigned int DAT_004bef98[3];
    unsigned char DAT_004befa4[4];
    unsigned int DAT_004befa8[3];
    unsigned char DAT_004befb4[4];
    unsigned int DAT_004befb8[3];
    unsigned char DAT_004befc4[4];
    unsigned int DAT_004befc8[3];
    unsigned char DAT_004befd4[4];
    unsigned int DAT_004befd8[15];
    unsigned char DAT_004bf014[4];
    unsigned int DAT_004bf018[7];
    unsigned char DAT_004bf034[4];
    unsigned int DAT_004bf038[3];
    unsigned char DAT_004bf044[4];
    unsigned int DAT_004bf048[3];
    unsigned char DAT_004bf054[4];
    unsigned int DAT_004bf058[3];
    unsigned char DAT_004bf064[4];
    unsigned int DAT_004bf068[3];
    unsigned char DAT_004bf074[4];
    unsigned int DAT_004bf078[3];
    unsigned char DAT_004bf084[4];
    unsigned int DAT_004bf088[3];
    unsigned char DAT_004bf094[4];
    unsigned int DAT_004bf098[3];
    unsigned char DAT_004bf0a4[4];
    unsigned int DAT_004bf0a8[3];
    unsigned char DAT_004bf0b4[4];
    unsigned int DAT_004bf0b8[3];
    unsigned char DAT_004bf0c4[4];
    unsigned int DAT_004bf0c8[3];
    unsigned char DAT_004bf0d4[4];
    unsigned int DAT_004bf0d8[3];
    unsigned char DAT_004bf0e4[4];
    unsigned int DAT_004bf0e8[3];
    unsigned char DAT_004bf0f4[4];
    unsigned int DAT_004bf0f8[3];
    unsigned char DAT_004bf104[4];
    unsigned int DAT_004bf108[3];
    unsigned char DAT_004bf114[4];
    unsigned int DAT_004bf118[3];
    unsigned char DAT_004bf124[4];
    unsigned int DAT_004bf128[3];
    unsigned char DAT_004bf134[4];
    unsigned int DAT_004bf138[3];
    unsigned char DAT_004bf144[4];
    unsigned int DAT_004bf148[3];
    unsigned char DAT_004bf154[4];
    unsigned int DAT_004bf158[3];
    unsigned char DAT_004bf164[4];
    unsigned int DAT_004bf168[3];
    unsigned char DAT_004bf174[4];
    unsigned int DAT_004bf178[3];
    unsigned char DAT_004bf184[4];
    unsigned int DAT_004bf188[3];
    unsigned char DAT_004bf194[4];
    unsigned int DAT_004bf198[3];
    unsigned char DAT_004bf1a4[4];
    unsigned int DAT_004bf1a8[3];
    unsigned char DAT_004bf1b4[4];
    unsigned int DAT_004bf1b8[3];
    unsigned char DAT_004bf1c4[4];
    unsigned int DAT_004bf1c8[3];
    unsigned char DAT_004bf1d4[4];
    unsigned int DAT_004bf1d8[3];
    unsigned char DAT_004bf1e4[4];
    unsigned int DAT_004bf1e8[3];
    unsigned char DAT_004bf1f4[4];
    unsigned int DAT_004bf1f8[7];
    unsigned char DAT_004bf214[4];
    unsigned int DAT_004bf218[3];
    unsigned char DAT_004bf224[4];
    unsigned int DAT_004bf228[3];
    unsigned char DAT_004bf234[4];
    unsigned int DAT_004bf238[3];
    unsigned char DAT_004bf244[4];
    unsigned int DAT_004bf248[3];
    unsigned char DAT_004bf254[4];
    unsigned int DAT_004bf258[3];
    unsigned char DAT_004bf264[4];
    unsigned int DAT_004bf268[3];
    unsigned char DAT_004bf274[4];
    unsigned int DAT_004bf278[2];
    unsigned char DAT_004bf280[4];
    unsigned int DAT_004bf284[3];
    unsigned char DAT_004bf290[4];
    unsigned int DAT_004bf294[3];
    unsigned char DAT_004bf2a0[4];
    unsigned int DAT_004bf2a4[3];
    unsigned char DAT_004bf2b0[4];
    unsigned int DAT_004bf2b4[3];
    unsigned char DAT_004bf2c0[4];
    unsigned int DAT_004bf2c4[3];
    unsigned char DAT_004bf2d0[4];
    unsigned int DAT_004bf2d4[8];
    unsigned char DAT_004bf2f4[4];
    unsigned int DAT_004bf2f8[3];
    unsigned char DAT_004bf304[4];
    unsigned int DAT_004bf308[3];
    unsigned char DAT_004bf314[4];
    unsigned int DAT_004bf318[3];
    unsigned char DAT_004bf324[4];
    unsigned int DAT_004bf328[3];
    unsigned char DAT_004bf334[4];
    unsigned int DAT_004bf338[15];
    unsigned char DAT_004bf374[4];
    unsigned int DAT_004bf378[3];
    unsigned char DAT_004bf384[4];
    unsigned int DAT_004bf388[7];
    unsigned char DAT_004bf3a4[4];
    unsigned int DAT_004bf3a8[7];
    unsigned char DAT_004bf3c4[4];
    unsigned int DAT_004bf3c8[7];
    unsigned char DAT_004bf3e4[4];
    unsigned int DAT_004bf3e8[11];
    unsigned char DAT_004bf414[4];
    unsigned int DAT_004bf418[3];
    unsigned char DAT_004bf424[4];
    unsigned int DAT_004bf428[3];
    unsigned char DAT_004bf434[4];
    unsigned int DAT_004bf438[3];
    unsigned char DAT_004bf444[4];
    unsigned int DAT_004bf448[3];
    unsigned char DAT_004bf454[4];
    unsigned int DAT_004bf458[3];
    unsigned char DAT_004bf464[4];
    unsigned int DAT_004bf468[3];
    unsigned char DAT_004bf474[4];
    unsigned int DAT_004bf478[3];
    unsigned char DAT_004bf484[4];
    unsigned int DAT_004bf488[3];
    unsigned char DAT_004bf494[4];
    unsigned int DAT_004bf498[3];
    unsigned char DAT_004bf4a4[4];
    unsigned int DAT_004bf4a8[15];
    unsigned char DAT_004bf4e4[4];
    unsigned int DAT_004bf4e8[7];
    unsigned char DAT_004bf504[4];
    unsigned int DAT_004bf508[3];
    unsigned char DAT_004bf514[4];
    unsigned int DAT_004bf518[3];
    unsigned char DAT_004bf524[4];
    unsigned int DAT_004bf528[3];
    unsigned char DAT_004bf534[4];
    unsigned int DAT_004bf538[3];
    unsigned char DAT_004bf544[4];
    unsigned int DAT_004bf548[3];
    unsigned char DAT_004bf554[4];
    unsigned int DAT_004bf558[3];
    unsigned char DAT_004bf564[4];
    unsigned int DAT_004bf568[3];
    unsigned char DAT_004bf574[4];
    unsigned int DAT_004bf578[3];
    unsigned char DAT_004bf584[4];
    unsigned int DAT_004bf588[3];
    unsigned char DAT_004bf594[4];
    unsigned int DAT_004bf598[3];
    unsigned char DAT_004bf5a4[4];
    unsigned int DAT_004bf5a8[3];
    unsigned char DAT_004bf5b4[4];
    unsigned int DAT_004bf5b8[3];
    unsigned char DAT_004bf5c4[4];
    unsigned int DAT_004bf5c8[3];
    unsigned char DAT_004bf5d4[4];
    unsigned int DAT_004bf5d8[3];
    unsigned char DAT_004bf5e4[4];
    unsigned int DAT_004bf5e8[3];
    unsigned char DAT_004bf5f4[4];
    unsigned int DAT_004bf5f8[3];
    unsigned char DAT_004bf604[4];
    unsigned int DAT_004bf608[3];
    unsigned char DAT_004bf614[4];
    unsigned int DAT_004bf618[3];
    unsigned char DAT_004bf624[4];
    unsigned int DAT_004bf628[3];
    unsigned char DAT_004bf634[4];
    unsigned int DAT_004bf638[3];
    unsigned char DAT_004bf644[4];
    unsigned int DAT_004bf648[3];
    unsigned char DAT_004bf654[4];
    unsigned int DAT_004bf658[3];
    unsigned char DAT_004bf664[4];
    unsigned int DAT_004bf668[3];
    unsigned char DAT_004bf674[4];
    unsigned int DAT_004bf678[3];
    unsigned char DAT_004bf684[4];
    unsigned int DAT_004bf688[3];
    unsigned char DAT_004bf694[4];
    unsigned int DAT_004bf698[3];
    unsigned char DAT_004bf6a4[4];
    unsigned int DAT_004bf6a8[3];
    unsigned char DAT_004bf6b4[4];
    unsigned int DAT_004bf6b8[3];
    unsigned char DAT_004bf6c4[4];
    unsigned int DAT_004bf6c8[3];
    unsigned char DAT_004bf6d4[4];
    unsigned int DAT_004bf6d8[3];
    unsigned char DAT_004bf6e4[4];
    unsigned int DAT_004bf6e8[3];
    unsigned char DAT_004bf6f4[4];
    unsigned int DAT_004bf6f8[3];
    unsigned char DAT_004bf704[4];
    unsigned int DAT_004bf708[3];
    unsigned char DAT_004bf714[4];
    unsigned int DAT_004bf718[3];
    unsigned char DAT_004bf724[4];
    unsigned int DAT_004bf728[3];
    unsigned char DAT_004bf734[4];
    unsigned int DAT_004bf738[6];
    unsigned char DAT_004bf750[4];
    unsigned int DAT_004bf754[3];
    unsigned char DAT_004bf760[4];
    unsigned int DAT_004bf764[3];
    unsigned char DAT_004bf770[4];
    unsigned int DAT_004bf774[3];
    unsigned char DAT_004bf780[4];
    unsigned int DAT_004bf784[3];
    unsigned char DAT_004bf790[4];
    unsigned int DAT_004bf794[3];
    unsigned char DAT_004bf7a0[4];
    unsigned int DAT_004bf7a4[15];
} SWR_BLOCK(swr_own_swrPlayerHUD_lightStreakParam) __attribute__((aligned(16))) = {
    .swrPlayerHUD_lightStreakParam = 1500.0f,
    .DAT_004b957c = "~f1~s%d",
    .DAT_004b9584 = "~s%d",
    .DAT_004b958c = {
        (void*)((unsigned char*)&swr_own_swrPlayerHUD_lightStreakParam + 0x84) /* "data/lev01/out_spriteblock.bin" */,
        (void*)((unsigned char*)&swr_own_swrPlayerHUD_lightStreakParam + 0x64) /* "data/lev01/out_splineblock.bin" */,
        (void*)((unsigned char*)&swr_own_swrPlayerHUD_lightStreakParam + 0x44) /* "data/lev01/out_textureblock.bin" */,
        (void*)((unsigned char*)&swr_own_swrPlayerHUD_lightStreakParam + 0x24) /* "data/lev01/out_modelblock.bin" */,
    },
    .DAT_004b959c = "data/lev01/out_modelblock.bin",
    .DAT_004b95bc = "data/lev01/out_textureblock.bin",
    .DAT_004b95dc = "data/lev01/out_splineblock.bin",
    .DAT_004b95fc = "data/lev01/out_spriteblock.bin",
    .DAT_004b9640 = {
        0x01000000, 0x00868888, 0x88010000, 0x00408888, 0x02000000, 0x0091fe9e, 0x27000000,
        0x00748888, 0x07000000, 0x00faffff, 0xff070000, 0x00faffff, 0x6f000000, 0x00faffff,
        0x8f000000, 0xc0ffffff, 0x0d000000, 0x00f8ffff, 0xff0b0000, 0x20feffff, 0xff040000,
        0x20ffffff,
    },
    .DAT_004b9698 = -0.5f,
    .DAT_004b969c = {
        0xf0ffffff, 0x4f000000, 0x00f6ffff, 0xff0d0000, 0x30feffff, 0xff0d0000, 0x20ffefe8,
        0xdf020000, 0xf0ffffff, 0xaf000000, 0x00f3ffff, 0xff4f0000, 0x10fdefd1, 0xff6f0000,
        0x20ffdfa0, 0xff050000, 0xf0ff1ffc, 0xef020000, 0x00f2ffff, 0xff8f0000, 0x00fcef91,
        0xffbf0000, 0x10feff52, 0xff070000, 0xe0ff1ff8, 0xff060000, 0x00d1fffc, 0xffcf0000,
        0x00f9ff43, 0xffef0000, 0x00faff06, 0xff1c0000, 0xc0ff5ff4, 0xff0a0000, 0x00b0ffbb,
        0xffef0200, 0x00f3ff29, 0xfdff0500, 0x00f6ff09, 0xff2f0000, 0x70ffafd0, 0xff2f0000,
        0x0090ffab, 0xfeff0400, 0x00a0feaf, 0xf9ff0a00, 0x00e3ff1c, 0xff5f0000, 0x20ffdfb0,
        0xfe7f0000, 0x0070ff6d, 0xffff0800, 0x0000f7ff, 0xf3ff0c00, 0x00506605, 0xffaf0000,
        0x00feff72, 0xfcdf0000, 0x0060ff3f, 0xffff0c00, 0x0000f9ff, 0xe1ff3e00,
    },
    .DAT_004b9798 = {0xffef0000, 0x00faff27, 0xf6ff0200, 0x0040ff5f, 0xeaff1f00, 0x0020ffef, 0xa0ff5f00},
    .DAT_004b97b8 = {
        0xfeff0200, 0x00f5ff0b, 0xf2ff0900, 0x0020fe8f, 0xb0ff6f00, 0x0020ffdf, 0x70ff9f00,
        0x00006666, 0xfaff0700, 0x00f2ff1e, 0xe7ff1e00, 0x0000fddf, 0x63ffaf00, 0x0010fdff,
        0x33ffdf01, 0x0000ffff, 0xf5ff0b00, 0x00b0ff4f, 0xffff6f00, 0x0000fcff, 0x26ffef00,
        0x0000f9ff, 0x09fdff02, 0x0000f9ff, 0xf2ff1d00, 0x0090ff7f, 0xffffaf00, 0x0000faff,
        0x0afeff03, 0x0000f6ff, 0x0cfbff05, 0x0000f4ff, 0xd1ff4f00, 0x0050ffcf, 0xdfffef02,
        0x0000f8ff, 0x4efbff07, 0x0000f3ff, 0x1ef7ff08, 0x0000e0ff, 0x94ff7f00, 0x0010feff,
        0x1cfbff06, 0x0000f4ff, 0xeffdff0b, 0x0000c0ff, 0x9ffaff0a, 0x000070ff, 0xdfffbf00,
        0x0000fbff, 0x0ef6ff0c, 0x0000f2ff, 0xffffff2e, 0x000060ff, 0xffffff0a, 0x000010fd,
        0xffffef02, 0x0000f4ff, 0x2ff1ff0f, 0x0000f0ff, 0xffffff5f, 0x000000ea, 0xffffff04,
        0x000000c3, 0xffffff05, 0x000080fe, 0x3a80aa0a, 0x000090aa, 0xa9aaaa4a, 0x00000060,
        0xb8dd6b00, 0x00000010, 0xaaaaaa05, 0x00000094,
    },
    .DAT_004b9920 = {
        0x18000000, 0x00858888, 0x78000000, 0x00708888, 0x9e020000, 0x000080fe, 0x88380000,
        0x00877850, 0x6f000000, 0x00f7ffff, 0xff050000, 0x00a0ffff, 0xff5f0000, 0x0000f9ff,
        0xff9f0000, 0x00fdff73, 0xaf000000, 0x00f3ffff, 0xff080000, 0x0060ffff, 0xffff0400,
        0x0020feff, 0xffcf0000, 0x00faff37, 0xef000000, 0x00e0ffff, 0xff0b0000, 0x0030ffff,
        0xf9ff0e00, 0x0030ffdf, 0xfeef0200, 0x00f6ff1c, 0xff030000, 0x005067ff, 0xff2e0000,
        0x000075f8, 0xb0ff5f00, 0x0020fedf, 0xfbff0500, 0x00f1ff1f, 0xff080000, 0x000000fa,
        0xff4f0000, 0x000000b0, 0x73ffaf00, 0x0010fcff, 0xf7ff0900, 0x00d0ff4f, 0xff0c0000,
        0x000000f5, 0xff9f0000, 0x00000080, 0x27ffdf00, 0x0000f9ff, 0xf3ff0e00, 0x0080ff9f,
        0xff2e0000, 0x000000f1, 0xffdf0000, 0x00000050, 0x09feff04, 0x0000e6ee, 0xe6ff3f00,
        0x0040ffdf, 0xff5f0000, 0x000093fa, 0xffff0200, 0x000040a9, 0x00faff08,
    },
    .DAT_004b9a38 = {
        0xffff7f00, 0x0010ffff, 0xff9f0000, 0x0000f3ff, 0xffff0600, 0x000050ff, 0x12f5ff0b,
        0x00001022, 0xffffcf00, 0x0000fbff, 0xffcf0000, 0x0000d0ff, 0xffff0a00, 0x000000ff,
        0xffe7ff2e, 0x0000a0ff, 0xffffef01, 0x0000f7ff, 0xffff0200, 0x000090dd, 0xfdff0e00,
        0x000000da, 0xffa9ff4f, 0x000050ff, 0xefffff05, 0x0000f4ff, 0xfbff0500, 0x00000021,
        0xe1ff4f00, 0x00000021, 0xff89ff7f, 0x000010ff, 0x4ff9ff09, 0x0000d1ff, 0xf8ff0900,
    },
    .DAT_004b9ac8 = 0xa0ff8f00,
    .DAT_004b9ad0 = {0xff52ffcf, 0x000000fc, 0x6ff4ff0c, 0x0000a0ff, 0xf4ff0d00},
    .DAT_004b9ae8 = {0x50ffbf00, 0x01000000, 0xff17feff, 0x000000f8},
    .DAT_004b9af8 = -1.8906f,
    .DAT_004b9afc = {0x000070ff, 0xd0ff2f00},
    .DAT_004b9b08 = {
        0x20ffef01, 0x04000000, 0xff0bfcff, 0x000000f3, 0xffb1ff5f, 0x000020ff, 0xd3ff6f00,
        0x00000042, 0x00fcff04, 0x08000000, 0xff1ef8ff, 0x000000e1, 0xff73ff8f, 0x000000fe,
        0xffffbf00, 0x000000f8, 0x00f8ff07, 0x0a000000, 0xff9ffaff, 0x000000a0, 0xff47ffcf,
        0x000000fa, 0xffffef01, 0x000000f2, 0x00f5ff0c, 0x09000000, 0xffffffff, 0x02000060,
        0xff1bfeff, 0x000000f5, 0xffffff05, 0x000000e0, 0x00f2ff2f, 0x03000000, 0xffceffff,
        0x07000040, 0xff1ffbff, 0x000000f1, 0xaaaaaa05, 0x00000070, 0x0070aa2a,
    },
    .DAT_004b9bb0 = {0xa826db7c, 0x06000010, 0xaa29a5aa, 0x00000080},
    .DAT_004b9c00 = {0x28000000, 0x00006088, 0x88580000, 0x00000030, 0x27708818, 0x00004088, 0x84880300},
    .DAT_004b9c20 = {0x8f000000, 0x0000a0ff, 0xffff0000, 0x00000030, 0xbfb0ff7f, 0x000020ff, 0xf6ff0b00},
    .DAT_004b9c40 = {0xcf000000, 0x000050ff, 0xfdff0300},
    .DAT_004b9c50 = {0xff63ffbf, 0x000000f9, 0xe3ff0f00},
    .DAT_004b9c60 = {0xef010000, 0x000010ff, 0xfaff0800},
    .DAT_004b9c70 = {0xff2affdf, 0x000000e2, 0xd0ff3f00},
    .DAT_004b9c80 = {0xff060000, 0x000000fd, 0xf5ff0c00, 0x04000000, 0xff4ffdff, 0x00000080, 0x90ff9f00},
    .DAT_004b9ca0 = {0xff090000, 0x000000f8, 0xf1ff1e00, 0x08000000, 0xffbff8ff, 0x00000010, 0x50ffdf00},
    .DAT_004b9cc0 = {0xff1d0000, 0x000000f4, 0xd0ff5f00, 0x0c000000, 0xf7fff9ff},
    .DAT_004b9cd8 = 0x10ffff03,
    .DAT_004b9ce0 = {0xff3f0000, 0x000000d1, 0x80ff9f00, 0x2e000000, 0xe1ffeeff},
    .DAT_004b9cf8 = 0x00fcff07,
    .DAT_004b9d00 = {0xff6f0000, 0x000000a0, 0x40ffbf00, 0x4f000000, 0x60ffffff},
    .DAT_004b9d18 = 0x00f7ff0a,
    .DAT_004b9d20 = {0xffaf0000, 0x00000060, 0x20ffef02, 0x8f000000, 0x10fdffff},
    .DAT_004b9d38 = 0x00f3ff1d,
    .DAT_004b9d40 = {0xffdf0100, 0x00000030, 0x00fbff05, 0xcf000000, 0x00fcffff},
    .DAT_004b9d58 = 0x00d1ff3f,
    .DAT_004b9d60 = {0xfdff0200, 0x00000010, 0x00f8ff09, 0xff010000, 0x00fcffff},
    .DAT_004b9d78 = 0x00a0ff6f,
    .DAT_004b9d80 = 0xfbff0700,
    .DAT_004b9d88 = {0x00f4ff0d, 0xff060000, 0x00fcffff},
    .DAT_004b9d98 = 0x0060ffaf,
    .DAT_004b9da0 = 0xf6ff0b00,
    .DAT_004b9da8 = {0x00d1ff2f, 0xff0a0000, 0x00fcfffa, 0x01000000, 0x0030ffef},
    .DAT_004b9dc0 = 0xf2ff0f00,
    .DAT_004b9dc8 = {0x00b0ff7f, 0xff0e0000, 0x00fbfff7, 0x03000000, 0x0010fdff},
    .DAT_004b9de0 = 0xe0ff4f00,
    .DAT_004b9de8 = {0x0060ffbf, 0xff3f0000, 0x00faffe6, 0x07000000, 0x0000faff},
    .DAT_004b9e00 = {0x90ff8f00, 0x03000000, 0x0020ffff, 0xff7f0000, 0x00faffa6, 0x0b000000, 0x0043f9ff},
    .DAT_004b9e20 = {0x50ffcf00, 0x8f000000, 0x0000fdff, 0xffbf0000, 0x00faff67, 0x1f000000, 0x00fbffff},
    .DAT_004b9e40 = {0x10ffef03, 0xff020000, 0x0000f7ff, 0xffef0200, 0x00faff29, 0x5f000000, 0x00f5ffff},
    .DAT_004b9e60 = {0x00fbff07, 0xff050000, 0x0000b0ff, 0xfdff0500, 0x00faff0a, 0xaf000000, 0x00f1ffff},
    .DAT_004b9e80 = {0x00a5aa05, 0xaa050000, 0x000000a7, 0xa6aa0400, 0x00a5aa07, 0x8a000000, 0x0070aaaa},
    .DAT_004b9ee0 = {0x68000000, 0x88058488, 0x00006088, 0x00874800, 0x00008468, 0xdf060000, 0x000020fb},
    .DAT_004b9f00 = {0xff030000, 0xff0df5ff, 0x0000a0ff, 0x02ffdf00, 0x0000f5ef, 0xffdf0100, 0x0000d1ff},
    .DAT_004b9f20 = {0xff060000, 0xff4ff2ff, 0x000060ff, 0x05feff01, 0x0000f3ff, 0xffff0b00, 0x0000f5ff},
    .DAT_004b9f40 = {0xff0a0000, 0xffaff0ff, 0x000020fe, 0x09feff05, 0x0000c1ff, 0xacff7f00, 0x0000f6ff},
    .DAT_004b9f60 = {0xff1d0000, 0xffefd1ff, 0x000000fc, 0x0cfeff0a, 0x000090ff, 0x0afeff00, 0x0000f6ff},
    .DAT_004b9f80 = {0xff3f0000, 0xffffa4ff, 0x000000f7, 0x2ffeff0d, 0x000060ff, 0x0dfdff04, 0x0000f2ff},
    .DAT_004b9fa0 = {0xff8f0000, 0xffff8bff, 0x000000f2, 0x5ffeff4f, 0x000020fe, 0x2ff8ff09, 0x0000d1ff},
    .DAT_004b9fc0 = {0xffcf0000, 0xffff7fff, 0x000000e0, 0x8fffff7f, 0x000000fc, 0x5ff3ff0d, 0x0000a0ff},
    .DAT_004b9fe0 = {0xfdff0000, 0xffefbfff, 0x000000a0, 0xcfffffaf, 0x000000f7, 0xaff1ff3f, 0x000060ff},
    .DAT_004ba000 = {0xfbff0500, 0xffceefff, 0x01000050, 0xffffffdf, 0x000000f4, 0xdfa1ff7f, 0x000030ff},
    .DAT_004ba020 = {0xfaff0900, 0xffbffeff, 0x03000030, 0xffffffff, 0x000000f0, 0xff63ffbf, 0x000010fd},
    .DAT_004ba040 = {0xbcff0d00, 0xfcaffbff, 0x07000010, 0xffffffff, 0x010000a0, 0xff28ffdf, 0x000000fb},
    .DAT_004ba060 = {0x7eff3f00, 0xf9cff9ff, 0x0c000000, 0xffffddff, 0x03000060, 0xff1cfdff, 0x000000f6},
    .DAT_004ba080 = {0x4fff6f00, 0xf6ffe6ff, 0x0f000000, 0xffff8eff, 0x06000030, 0xff1ff9ff, 0x000000f2},
    .DAT_004ba0a0 = {0x5ffdaf00, 0xe3ffb5ff, 0x4f000000, 0xfdff4fff, 0x0a000010, 0xff4ff5ff, 0x000000d0},
    .DAT_004ba0c0 = {0x6ff9df01, 0xd0ff4bff, 0x9f000000, 0xf9ff2ffd, 0x1e000000, 0xff8fe2ff, 0x00000080},
    .DAT_004ba0e0 = {0x7ff6ff03, 0x90ff1ffd, 0xcf000000, 0xf6ff2ff9, 0x2f000000, 0xffdfc0ff, 0x00000020},
    .DAT_004ba100 = {0xaff2ff06, 0x40ff4ff7, 0xef020000, 0xf3ff1ff4},
    .DAT_004ba110 = 0.5f,
    .DAT_004ba114 = 0xfbffc8ff,
    .DAT_004ba120 = {0xcfd0ff0b, 0x00ff9ff3, 0xff070000, 0xd0ff2ff2, 0x2f000000, 0xe2ffffff},
    .DAT_004ba140 = {0xef90ff0f, 0x00fcefc0, 0xff0b0000, 0xa0ff4fc0, 0x0a000000, 0x50fdffff},
    .DAT_004ba160 = {0x9a31aa0a, 0x00a59a50, 0xaa080000, 0x40aa3a50, 0x01000000, 0x00a3dcac},
    .DAT_004ba1c0 = {0x78000000, 0x00408888},
    .DAT_004ba1cc = {0x00509947, 0x03000000, 0x00414444},
    .DAT_004ba1dc = {0x00719948, 0xff050000, 0x00faffff, 0x08000000, 0x00e8ffdf},
    .DAT_004ba1f0 = 0.03125f,
    .DAT_004ba1f4 = {
        0x60dcdddd, 0x08000000, 0x10fbffdf, 0xff080000, 0x00ffffff, 0x8f000000, 0x30ffffff,
        0x6f000000, 0xe1ffffff, 0x8f000000, 0x60ffffff, 0xff0b0000, 0x00feffff, 0xff050000,
        0x60ffeffe, 0xaf000000, 0xf3ffffff, 0xff030000, 0x80ffdffe, 0xff2e0000, 0x00fccff1,
        0xff0c0000, 0x60ffaff4, 0xff000000, 0xf2ff7dff, 0xff080000, 0x50ff8ff5, 0xff4f0000,
        0x00f9dfb0, 0xff4f0000, 0x50ffcfd0, 0xff030000, 0xd1ff0cfd, 0xff0d0000, 0x20ffafd0,
        0xff9f0000, 0x00f5ff81, 0xff7f0000, 0x10feff81, 0xff090000, 0xa0ff2ff9, 0xff3f0000,
        0x00ebceb0, 0xffdf0000, 0x00f1ff36, 0xffbf0000, 0x00fcff44, 0xff0d0000, 0x60ff5ff3,
        0xff6f0000, 0x003223e2, 0xfdff0200, 0x00a0ff2c, 0xffff0200, 0x00f8ff29, 0xff2e0000,
        0x10fedff6, 0xff8f0000, 0x000010fc, 0xffff0600, 0x0050ffef, 0xfbff0500, 0x00f3ff0d,
        0xff6f0000, 0x00f6fffe, 0xff5f0000, 0x0000c1ff, 0xffff0a00, 0x0010fcff, 0xf8ff0900,
        0x00f0ff2f, 0xffaf0000, 0x0030feff, 0xff1e0000, 0x0000f9ff, 0xffff0e00, 0x0000d4fe,
        0xf3ff0e00, 0x00b0ff7f, 0xffcf0000, 0x0090ffff, 0xff040000, 0x0020feff, 0xf9ff4f00,
        0x00000096, 0xe0ff1f00, 0x0060ffbf, 0xfeff0300, 0x00e0ff3f, 0x5f000000, 0x0040ffff,
        0xa0ff8f00,
    },
    .DAT_004ba368 = {0xb1ff6f00, 0x0020ffef, 0xfaff0500, 0x00c0ff1f, 0x17220100, 0x0040ffff, 0x50ffbf00},
    .DAT_004ba388 = {0x64ffbf00, 0x0010fcff, 0xf6ff0900, 0x0080ff4f, 0x70ee4e00, 0x0020feff, 0x20ffef01},
    .DAT_004ba3a8 = {0x27ffdf00, 0x0000f9ff, 0xf3ff0e00, 0x0040ff9f, 0x50ff7f00, 0x0000fdff, 0x00fcff04},
    .DAT_004ba3c8 = {0x0bfeef02, 0x0000f4ff, 0xd0ff2f00, 0x0010ffcf, 0x25feaf00, 0x0000f9ff, 0x00f8ff07},
    .DAT_004ba3e8 = 1.96872f,
    .DAT_004ba3ec = {0x0000d1ff, 0xa2ff6f00, 0x0000faef, 0x1cfccf00, 0x0000f2ff, 0x00f5ff0c},
    .DAT_004ba408 = {0xffffff04, 0x000050ff, 0x65ffcf00, 0x0000f7ff, 0xefffef00, 0x0000b0ff, 0x00f2ff0f},
    .DAT_004ba428 = {0xffffdf00, 0x000000c3, 0x29ffff01, 0x0000f4ff, 0xffffbf00, 0x000030ff, 0x0070aa0a},
    .DAT_004ba448 = 0xfcff3d00,
    .DAT_004ba450 = {0x1dfdff06, 0x0000d1ff, 0xffff3f00, 0x000000c3},
    .DAT_004ba468 = {0xff7f0000, 0x000000fe},
    .DAT_004ba478 = 0x62480100,
    .DAT_004ba488 = {0xff9f0000, 0x000000fc},
    .DAT_004ba4a8 = {0x88170000, 0x00000084},
    .DAT_004ba620 = 720.0f,
    .DAT_004ba624 = "DD1",
    .DAT_004ba628 = 524.0f,
    .DAT_004ba62c = 0x20442440,
    .DAT_004ba630 = 720.0f,
    .DAT_004ba634 = {
        0x30442410, 0x04000000, 0x10434444, 0xddbd0100, 0x00c1dddd, 0xdd3c0000, 0x40ddbdb1,
        0xddcd0200, 0x60ddad30, 0x1d000000, 0x10dddddd, 0xffff0400, 0x00d0ffff, 0xff7f0000,
        0x20feffa2, 0xffff0400, 0x30ffff13, 0x5f000000, 0x00feffff, 0xffff0700, 0x0090ffff,
        0xffaf0000, 0x00fbff65, 0xfeff0700, 0x00fbff07,
    },
    .DAT_004ba698 = -0.5f,
    .DAT_004ba69c = {
        0x00f9ffff, 0xffbc0700, 0x0030abff, 0xffdf0100, 0x00f8ff2a, 0xfbff0900, 0x00f6ff0c,
        0x9b000000, 0x00f4ffcf, 0xff2a0100, 0x000012fa, 0xfdff0300, 0x00f3ff1e, 0xf8ff0b00,
        0x00e2ff3f, 0x21000000, 0x00d1ff9f, 0xff0d0000, 0x000000f5, 0xfaff0600, 0x00e0ff2f,
        0xf4ff0c00, 0x00b0ff7f, 0x01000000, 0x0060ffef, 0xff2f0000, 0x000000f0, 0xf5ff0b00,
        0x00b0ff6f, 0xf2ff1d00, 0x0050ffdf, 0x08000000, 0x0000fdff, 0xff6f0000, 0x000000b0,
        0xf2ff1f00, 0x0060ffaf, 0xd4ff3f00, 0x0000feff, 0x1e000000, 0x0000f6ff, 0xffbf0000,
        0x00000070, 0xc0ff4f00, 0x0020ffdf, 0x99ff4f00, 0x0000f9ff, 0x8f000000, 0x0000c0ff,
        0xffdf0100, 0x00000030, 0x83ff8f00, 0x0010fdff, 0x9cff6f00, 0x0000f3ff, 0xef020000,
        0x000040ff, 0xfdff0300, 0x00000010,
    },
    .DAT_004ba788 = 32751.5f,
    .DAT_004ba78c = {0x0000f9ff, 0xaeff8f00, 0x0000c0ff, 0xff090000, 0x000000fc, 0xfaff0600},
    .DAT_004ba7a8 = {0x1affff02, 0x0000f5ff, 0xcffeaf00, 0x000060ff, 0xff2e0000, 0x000000f4, 0xf6ff0a00},
    .DAT_004ba7c8 = {0x1efbff06, 0x0000e3ff, 0xeffecf01, 0x000020fe, 0xff8f0000, 0x000000b0, 0xf3ff1d00},
    .DAT_004ba7e8 = {0x4ff7ff0a, 0x0000c0ff, 0xffffef01, 0x000000fa, 0xffff0200, 0x00000040, 0xd1ff3f00},
    .DAT_004ba808 = {0x9ff3ff1c, 0x000090ff, 0xffffff01, 0x000000f6, 0xfbff0a00},
    .DAT_004ba820 = 0xa0ff7f00,
    .DAT_004ba828 = {0xdfd1ff2e, 0x000050ff, 0xffffff05, 0x000000d0, 0xf1ff2f00},
    .DAT_004ba840 = 0x70ffcf00,
    .DAT_004ba848 = {0xffb4ff4f, 0x000000fe, 0xffffff07, 0x000000a0, 0xfeffaf00, 0x000000eb, 0x30ffff01},
    .DAT_004ba868 = {0xffffff5f, 0x000000f6, 0xffffff09, 0x00000030, 0xffffdf01, 0x000000f9, 0x00fdff05},
    .DAT_004ba888 = {0xffffff3f, 0x00000090, 0xfdffff0b},
    .DAT_004ba898 = {0xffffff05, 0x000000f5, 0x00f9ff0a},
    .DAT_004ba8a8 = 0xf8ffff06,
    .DAT_004ba8b0 = 0xf6ffff0f,
    .DAT_004ba8b8 = {0xffffff09, 0x000000f2},
    .DAT_004ba8c8 = 0x10952600,
    .DAT_004ba920 = 592.0f,
    .DAT_004ba924 = {0x30442420, 0x00304413},
    .DAT_004ba92c = 528.0f,
    .DAT_004ba930 = {0x00432420, 0x40440300, 0x00304403},
    .DAT_004ba940 = {0xdd9d0000, 0x80ddad40, 0x0060dd6d, 0xdd5d0000, 0x00d6bd80, 0xb0dd0d00, 0x0050de4d},
    .DAT_004ba960 = {0xffef0000, 0x60ffff13, 0x0030ffcf, 0xff7f0000, 0x00f4ff74, 0xc0ff0f00, 0x0020feaf},
    .DAT_004ba980 = {0xfeff0000, 0x23ffff08, 0x0000fcff, 0xff9f0000, 0x00c0ff69, 0x91ff0f00, 0x0000f8ef},
    .DAT_004ba9a0 = {0xfbff0300, 0x08ffff0d, 0x0000f7ff, 0xffaf0000, 0x0050ff6e, 0x66ff1f00, 0x0000e1ff},
    .DAT_004ba9c0 = {0xf7ff0600, 0x0dfcff3f, 0x0000f3ff, 0xffcf0000, 0x0000fecf, 0x5dff2f00, 0x000080ff},
    .DAT_004ba9e0 = {0xf3ff0900, 0x4ff9ff9f, 0x0000c0ff, 0xffef0000, 0x0000f8ff, 0x7fff2f00, 0x000010ff},
    .DAT_004baa00 = {0xf2ff0b00, 0xaff4ffef, 0x000060ff, 0xffef0000, 0x0000e1ff, 0xdffe2f00, 0x000000f7},
    .DAT_004baa20 = -32646.5f,
    .DAT_004baa24 = {0xeff4ffff, 0x000010ff, 0xffef0100, 0x000090ff, 0xffff2f00, 0x000000e2},
    .DAT_004baa40 = {0x8bff2e00, 0xffc8ffff, 0x000000fa, 0xffff0300, 0x000040ff, 0xffff5f00, 0x00000080},
    .DAT_004baa60 = {0x8eff4f00, 0xffabffff, 0x000000f5, 0xffff0700, 0x000010fd, 0xfeff6f00, 0x00000010},
    .DAT_004baa80 = {0xbfff7f00, 0xffaceffd, 0x000000e1, 0xffff0c00, 0x000010fd, 0xf9ff5f00},
    .DAT_004baaa0 = {0xdffd9f00, 0xffbffeeb, 0x00000080, 0xffff3f00, 0x000010fc, 0xf1ff5f00},
    .DAT_004baac0 = {0xeffebf00, 0xffdfffb8, 0x00000040, 0xffffaf00, 0x000000fb, 0x80ff6f00},
    .DAT_004baae0 = {0xffffef02, 0xfdffff89},
    .DAT_004baaec = {0xdffeff02, 0x000000fb, 0x30ffaf00},
    .DAT_004bab00 = {0xffffff02, 0xf9ffff2c},
    .DAT_004bab0c = {0xeffaff07, 0x000000fa, 0x10fddf01},
    .DAT_004bab20 = {0xfbffff05, 0xf4ffff1e},
    .DAT_004bab2c = {0xfff5ff0e, 0x000000f9, 0x00faff03},
    .DAT_004bab40 = {0xf5ffff07, 0xd0ffff2f},
    .DAT_004bab4c = {0xffa3ff4f, 0x000000f9, 0x00f5ff06},
    .DAT_004bab60 = {0xe0ffff0a, 0x70ffff4f},
    .DAT_004bab6c = {0xff46ffbf, 0x000000f6, 0x00e2ff0a},
    .DAT_004bab80 = {0x80ffff0c, 0x20ffff5f, 0x02000000, 0xff17feef, 0x000000f6, 0x00c0ff1d},
    .DAT_004baba0 = {0x30ffff0f, 0x00fbff7f, 0x08000000, 0xff07f8ff, 0x000000f5, 0x0090ff3f},
    .DAT_004bac18 = 0x20fadf07,
    .DAT_004bac34 = {0x02000000, 0xd0ffffcf},
    .DAT_004bac54 = {0x0c000000, 0xf2ffffff},
    .DAT_004bac74 = {0x7f000000, 0xf5ff58ff},
    .DAT_004bac90 = {0x00911900, 0xcf000000, 0xf3ff1afe},
    .DAT_004bacb0 = {0x00e16f00, 0xff030000, 0xf1ff0efa},
    .DAT_004bacd0 = {0x00a0af00, 0xee060000, 0xd0ff3fe6},
    .DAT_004bace0 = {0x98190000, 0x29000000, 0x00000096},
    .DAT_004bacf0 = 0x0060ef00,
    .DAT_004bacf8 = 0x90ff9f00,
    .DAT_004bad00 = {0xfb5f0000, 0x7f000000, 0x000000fa, 0x11000000, 0x1051ff15},
    .DAT_004bad18 = 0x40ffcf00,
    .DAT_004bad20 = {0xf59f0000, 0xaf000000, 0x000000f5, 0xbd010000, 0xd6ddffde, 0x11010000, 0x20ffef02},
    .DAT_004bad40 = {0xf1df0000, 0xdf010000, 0x660300e2, 0xff055066, 0xf4ffffff, 0xdd4d0000, 0x00faff66},
    .DAT_004bad60 = {0x80990000, 0x99010000, 0xff0a0070, 0xdd06a0ff, 0xc1ddfeef, 0xff9f0000, 0x00f5ffff},
    .DAT_004bad88 = {0xff1d0000, 0x210140ff, 0x1012f46f, 0xffdf0000, 0x00d1ffff},
    .DAT_004bada8 = {0xdd2c0000, 0x000000dd, 0x0000e07f, 0xfdff0300, 0x0040fdff},
    .DAT_004badc8 = {0x11020000, 0x00000011, 0x000090cf, 0xf4ff0600, 0x0000a2ac},
    .DAT_004badec = {0x02000000, 0x000040ff, 0x71870400},
    .DAT_004bae00 = 0x00734700,
    .DAT_004bae04 = 2.5625f,
    .DAT_004bae0c = {0x02000000, 0x00000098, 0x10220300},
    .DAT_004bae20 = {0x00f5bf00, 0xf2bf0000},
    .DAT_004bae34 = 0x90ff3f00,
    .DAT_004bae40 = {0x00e1ef01, 0xa0ef0000},
    .DAT_004bae54 = 7.9823f,
    .DAT_004bae60 = {0x00c0ff04, 0x60ff0400},
    .DAT_004bae74 = 0x10febf00,
    .DAT_004bae80 = {0x0050aa04, 0x10fd0400},
    .DAT_004bae94 = 0x00a78a00,
    .DAT_004baea4 = 0x00e60600,
    .DAT_004baec4 = 0x00701b00,
    .DAT_004baee4 = 0x00001200,
    .DAT_004baf30 = {0x01000000, 0x80190098},
    .DAT_004baf44 = 0x0000a06f,
    .DAT_004baf4c = {0x00f60a00, 0x05000000, 0xb05f00fb},
    .DAT_004baf64 = 0x0000fa06,
    .DAT_004baf6c = {0x0060af00, 0x0d000000, 0x10df00f1},
    .DAT_004baf84 = 0x00a06f00,
    .DAT_004baf8c = {0x0000f60a, 0x09000000, 0x00980090},
    .DAT_004bb058 = {0xb8ff0b00, 0x00000010},
    .DAT_004bb078 = 0x00fa0e00,
    .DAT_004bb098 = 0x704f0400,
    .DAT_004bb0ac = 0x0000fa0a,
    .DAT_004bb0b8 = 0x70df4400,
    .DAT_004bb0c4 = 0x606ff06f,
    .DAT_004bb0cc = 0x00a06faf,
    .DAT_004bb0d8 = 0x00f7fe00,
    .DAT_004bb0e0 = {0x06000000, 0x00f66ff0, 0x0a000000, 0x00fa06f6},
    .DAT_004bb0f8 = 0x00007700,
    .DAT_004bb118 = 0x00002000,
    .DAT_004bb14c = {0x0a000000, 0xbb0ba0bb, 0x00000090, 0x01b9bb00, 0x0000b7bb},
    .DAT_004bb164 = {0x7b020000, 0x0030d9ee, 0x7f000000, 0xffaf40ff, 0x00000020, 0x00ffef00, 0x0000fbff},
    .DAT_004bb184 = {0xff8f0000, 0x00f4ffff, 0xff030000, 0xf6ff05f9},
    .DAT_004bb198 = {0x00ffbf00, 0x0000fbff},
    .DAT_004bb1a4 = {0xfdff0b00, 0x00fcffbd, 0xff1e0000, 0xb0ff2ed0},
    .DAT_004bb1b8 = {0x10ffbf00, 0x0000ffdf},
    .DAT_004bb1c4 = {0x60ff8f00, 0x00ffef00, 0xfedf0000, 0x10fddf11},
    .DAT_004bb1d8 = {0x30ff9f00, 0x0000ffbf},
    .DAT_004bb1e4 = {0x00f8ff03, 0x00fcdf00, 0xf4ff0900, 0x00e2ff0b},
    .DAT_004bb1f8 = {0x30ff7f00, 0x0010ffbf},
    .DAT_004bb204 = {0x00f1ff0b, 0x00f6ff02, 0x70ff5f00, 0x0050ff6f},
    .DAT_004bb218 = {0x50ff7f00, 0x0030ff7f},
    .DAT_004bb224 = {0x0090ff1f, 0x00c0ff0b, 0x00ffef00, 0x0000fdff},
    .DAT_004bb238 = {0x40ff7f00, 0x0010ffbf},
    .DAT_004bb244 = {0x0640ff7f, 0x0010fbcf, 0x00ffdf00, 0x0000fdff},
    .DAT_004bb258 = {0x05f9ff03, 0x0000f5ff},
    .DAT_004bb264 = {0x5f00fecf, 0x000060fd, 0x10ffbf00, 0x0000ffdf},
    .DAT_004bb278 = {0x2ed0ff1e, 0x0000a0ff, 0x02000000, 0xaf00f9ff, 0x000010fb, 0x30ffbf00, 0x0000ffbf},
    .DAT_004bb298 = {
        0xdf11fecf, 0x000010fd, 0x07000000, 0x5e00f4ff, 0x0000d0ff, 0x30ff7f00, 0x0020ffbf,
        0x09000000, 0xff0bf4ff, 0x000000e2, 0x0c000000, 0x0400e0ff, 0x0000f5ff, 0x70ff7f00,
        0x0030ff7f, 0x4f000000, 0xff6f70ff, 0x00000050, 0x2f000000, 0x030090ff, 0x0000f9ff,
        0x70ff4f00, 0x0040ff7f, 0xef010000, 0xf9ff02fc,
    },
    .DAT_004bb300 = {0x8f000000, 0x070040ff, 0x0000f7ff, 0x30771700, 0x00307717, 0x77050000, 0x70770671},
    .DAT_004bb320 = {0xdf000000, 0x0b0000fe, 0x0000f4ff},
    .DAT_004bb340 = {0xff020000, 0x1f0000f9, 0x0000e0ff},
    .DAT_004bb360 = {0xff070000, 0x9f0000f3, 0x000070ff},
    .DAT_004bb380 = {0xff0d0000, 0xff1603d0, 0x000000fc},
    .DAT_004bb3a0 = {0xff3f0000, 0xffff6f80, 0x000000d2},
    .DAT_004bb3b0 = {0x77170000, 0x00000030, 0x10771700},
    .DAT_004bb3c0 = {0xff8f0000, 0xfaffff24, 0x00000010},
    .DAT_004bb3d0 = {0xffff0700, 0x000000f5, 0xe2ffff09},
    .DAT_004bb3e0 = {0x98690000, 0x50eaae02},
    .DAT_004bb3f0 = {0x0b911d00, 0x000000f7, 0xf81dd1af},
    .DAT_004bb410 = {0x3b000000, 0x040000f5, 0xf90b10fe},
    .DAT_004bb430 = {0xffdf1700, 0x0d0000f1, 0xf70d00f7},
    .DAT_004bb450 = {0x5f94df02, 0x2f0000b0, 0xf12f00f1},
    .DAT_004bb470 = {0x9f00f31d, 0x5f000050, 0x909f00f0},
    .DAT_004bb490 = {0xef04b07f, 0x7f000010, 0x10fe05f1},
    .DAT_004bb4b0 = {0xfbdffb7f, 0x1e000000, 0x00d2dffd},
    .DAT_004bb4d0 = {0xb977fd1b, 0x03000000, 0x0010d7bf},
    .DAT_004bb660 = {0x01000000, 0x14000000, 0x00000040, 0x00004044, 0x00110100, 0x11110100},
    .DAT_004bb678 = 512.0f,
    .DAT_004bb67c = {
        0x00000030, 0xde030000, 0xff050000, 0x1d0000fe, 0x0000fdff, 0x00facf00, 0xf8ffdf00,
        0xff4e0000, 0x000000f6, 0xfbcf0400, 0xe61f0000, 0xaf0400ff, 0x0000ffc9, 0x00f5ff07,
        0x9299ff03, 0x7eef0100, 0x000000fa, 0xf6ef0a00, 0x939f0000, 0xff0400ff, 0x0000fd78,
        0x00f1ef1e, 0x0014fc07, 0x1afe0800, 0x000000b5, 0xf07f0000, 0x3c570000, 0x240000fb,
        0x0000f63d, 0x00c0bfad, 0xb0fffe0c, 0x68fb0d00, 0x00000010, 0xd0af0000, 0x9f000000,
        0x0a0000e2, 0x0300a0ff, 0x0081eff7, 0xd0dff90f, 0xffff1f00, 0x000000a0, 0x80ef0000,
        0xff070000, 0x07000040, 0x0c00d0ef, 0x0031ffd4, 0x90df4004, 0xeff46f00, 0x000000a0,
        0x30ff0300, 0xf64f0000, 0x92190000, 0x7f00b0bf, 0x0010fe79, 0x50ff3245, 0xffc1af00,
        0x00000050, 0x00fe0700, 0x80ef0300, 0xe17f0000, 0xdf0080ef, 0x0070ffff, 0x00ff76ff,
        0xff86ef03, 0x00000010, 0x00fb0c00, 0x32fc0d00,
    },
    .DAT_004bb788 = -1400.0f,
    .DAT_004bb78c = {0xbb0040ff, 0x0070fccf, 0x00fb3bff, 0xfb5bff03},
    .DAT_004bb7a0 = {0x00f61f00, 0xfeff9f00, 0xeebf0000, 0x000000f9, 0x0030f15f, 0x00e2efff, 0xe3efff02},
    .DAT_004bb7c0 = {0x00902900, 0x96997900, 0xcb2a0000, 0x00000050, 0x00007059, 0x0020c96b, 0x20c96b00},
    .DAT_004bb81c = {0xd04d0000, 0x11010000, 0x00000011, 0x00003044, 0x00430400},
    .DAT_004bb830 = 33.0f,
    .DAT_004bb83c = {0xa0bf0000, 0xff5f0000, 0x4e0000f8, 0x0000f7ff, 0x70ffef04, 0xffdf0300, 0x00000060},
    .DAT_004bb85c = {0x40fe0400, 0xcf6b0000, 0xef0000f5, 0x0000fa9d, 0xb0cff91e, 0xdff90e00, 0x000000b0},
    .DAT_004bb87c = {0x00f90b00, 0x7f000000, 0xff0000d6, 0x0000f73e, 0x90dff17f, 0xeff35f00, 0x00000080},
    .DAT_004bb89c = {0x00e45f00, 0xef000000, 0xfe070060, 0x0000e17f, 0x50ffb2bf, 0xffc3bf00, 0x50040040},
    .DAT_004bb8bc = {0x0080cf00, 0xfd070000, 0xff050000, 0x000040ff, 0x30ff77ff, 0xff88ff00, 0xd00f0020},
    .DAT_004bb8dc = {0x0030fd06, 0xf70e0000, 0xfc2e0000, 0x000080ff, 0x00fcdeff, 0xfb3cff05, 0x700c0030},
    .DAT_004bb8fc = {0x0000f70d, 0xe07f0000, 0xd29f0000, 0x000060ff, 0x00f7bfcf, 0xf72ffe08},
    .DAT_004bb91c = {0x0000c06f, 0x70ef0000, 0x95ef0000, 0x030030ff, 0x00f35f32, 0xf25ffa0d},
    .DAT_004bb93c = {
        0x000060ef, 0x00fe0700, 0x5aff0000, 0x2f0000fc, 0x00d19ff6, 0xc1aff70f, 0x00850000,
        0x07000000, 0x000000fb, 0x00f80e00, 0xefff0000, 0x1f0000f4, 0x0030fefd, 0x30fefe0f,
        0x00f70700, 0x0f000000, 0x000000f5, 0x00903900,
    },
    .DAT_004bb984 = -966656.0f,
    .DAT_004bb988 = {0x06000030, 0x000092cc, 0x0092bc04, 0x00910600, 0x8f000000, 0x000000b0},
    .DAT_004bb9b8 = {0xfe000000, 0x00000050},
    .DAT_004bb9d8 = 0x85040000,
    .DAT_004bb9e0 = {0x01000000, 0x00002078, 0xb4ce1700, 0x03000000, 0x0070dcad, 0x68000000, 0x00007088},
    .DAT_004bba00 = {0x0a000000, 0x000020ff, 0xffffaf00, 0x4f000030, 0x00f6ffff, 0xff030000, 0x0000b0ff},
    .DAT_004bba20 = {0xbf020000, 0x000000fd, 0xffffff08, 0xcf000080, 0x00faffff, 0xff090000, 0x000080ff},
    .DAT_004bba40 = {0xff8f0200, 0x000010fa, 0xff6dff0e, 0xff030090, 0x00fbcff8, 0xff1e0000, 0x000060ff},
    .DAT_004bba60 = {0xffff0800, 0x000000f8, 0xff0bfc5f, 0xff070090, 0x00f9bff2, 0xff7f0000, 0x000020ff},
    .DAT_004bba80 = {0xffff0a00, 0x000000f5, 0xff1ef99f, 0xff0a0070, 0x00f7efd0, 0xffdf0000, 0x000000fe},
    .DAT_004bbaa0 = {0xff4d0200, 0x000000f2, 0xff6ff6cf, 0xcc0a0030, 0x00f4ff83, 0xdffe0500, 0x000000fb},
    .DAT_004bbac0 = {0xff0c0000, 0x000000d0, 0xfcdf6266},
    .DAT_004bbad0 = {0x00c0ff08, 0xfffa0b00, 0x000000f8},
    .DAT_004bbae0 = {0xff0e0000, 0x000000a0, 0xf6ff0700, 0x08000000, 0x0030fecf, 0xfff83f00, 0x000000f4},
    .DAT_004bbb00 = {0xff2f0000, 0x00000070, 0xc0ff2e00, 0x0d000000, 0x0000f9ff, 0xffc79f00, 0x000000f1},
    .DAT_004bbb20 = {0xff5f0000, 0x00000040, 0x40ffaf00, 0x2f000000, 0x0030ffff, 0xff7aff00, 0x000000d0},
    .DAT_004bbb40 = {0xff8f0000, 0x00000010, 0x00faff05, 0x14000000, 0x0040ffcf, 0xff2dff07, 0x000000a0},
    .DAT_004bbb60 = 0xfcbf0000,
    .DAT_004bbb68 = {0x00e2ff1d, 0x62660200, 0x0030ff8f, 0xff1ffa0d, 0x00000080},
    .DAT_004bbb80 = 0xf9ef0000,
    .DAT_004bbb88 = {0x0060ff8f, 0xf4ff0600, 0x0000fe9f, 0xff8ff96f, 0x00000090},
    .DAT_004bbba0 = {0xf7ff0300, 0x03000000, 0x0000fbff, 0xf1ff0800, 0x0000fbcf, 0xffffff9f, 0x000000f0},
    .DAT_004bbbc0 = {0xf4ff0600, 0x0b000000, 0x0000e2ff, 0xc1ff0b00, 0x0000f8ff, 0xffffffcf, 0x000000d0},
    .DAT_004bbbe0 = {0xf1ff0900, 0x5f000000, 0x000060ff, 0x94ff0e00, 0x0000f5ff, 0xffffffff, 0x000000a0},
    .DAT_004bbc00 = {0xc1ff0c00, 0xdf000000, 0x00b7cbff, 0x99ff0f00, 0x0001d0ff, 0xf9ff3533, 0x00000010},
    .DAT_004bbc20 = {0x90ff1e00, 0xff050000, 0x00f7ffff, 0xffff0f00, 0x000070ff, 0xf4ff0500},
    .DAT_004bbc40 = {0x60ff3f00, 0xff080000, 0x00f4ffff, 0xffff0b00, 0x000010fb, 0xf1ff0800},
    .DAT_004bbc60 = {0x30bb4b00, 0xbb080000, 0x00b1bbbb, 0xfecf0200, 0x00000081, 0x90bb0800},
    .DAT_004bbcc0 = {0x88020000, 0x00828888, 0xdb8c0100, 0x00000050, 0x60888878, 0x6b000000, 0x000081ec},
    .DAT_004bbce0 = {0xff070000, 0x00f2ffff, 0xffff1c00, 0x010000f4, 0x90ffffff, 0xff090000, 0x0000f9ff},
    .DAT_004bbd00 = {0xff0a0000, 0x00d0ffff, 0xffffbf00, 0x030010f9, 0x60ffffff, 0xff5f0000, 0x0000fcff},
    .DAT_004bbd20 = {0xff0d0000, 0x0080bbcb, 0xdff6ff04, 0x030030f9, 0x20ffffff, 0xfacf0100, 0x0000fdaf},
    .DAT_004bbd40 = {0xff2f0000, 0x00000020, 0xdfc0ff0a, 0x000010f9, 0x10fe7f33, 0xf4ff0200, 0x0000fc9f},
    .DAT_004bbd60 = {0xfe6f0000, 0x00002003, 0xdd91ff0d, 0x000000d6, 0x00fa9f00, 0xf1ff0500, 0x0000f9cf},
    .DAT_004bbd80 = {0xfc9f0000, 0x0000f8af, 0x0060ff2f},
    .DAT_004bbd90 = {0x00f4ef01, 0xc1ff1800, 0x0000f6ef},
    .DAT_004bbda0 = {0xffcf0000, 0x0000ffff, 0xc66aff5f},
    .DAT_004bbdb0 = 0x00e0ff06,
    .DAT_004bbdb4 = -32644.5f,
    .DAT_004bbdb8 = 0x0000e1ff,
    .DAT_004bbdc0 = {0xffff0100, 0x0100ffff, 0xffefff8f, 0x00000030, 0x00a0ff0a, 0xffff0600, 0x000050fe},
    .DAT_004bbde0 = {0xf6ff0400, 0x0000ff9f, 0xffffffbf, 0x00000060, 0x0040ff2f, 0xffff0500, 0x000000fb},
    .DAT_004bbe00 = {0xa1bb0500, 0x0000fdaf, 0xff9ffcef, 0x00000050, 0x0000fe7f, 0xffff2e00, 0x000040ff},
    .DAT_004bbe24 = {0x0200facf, 0xff5ff6ff, 0x00000030, 0x0000f9bf, 0x8ffd8f00, 0x000060ff},
    .DAT_004bbe40 = {0x01000000, 0x0500f7ff, 0xfe8ff3ff, 0x02000010, 0x0000f4ff, 0x3ff8df00, 0x000040ff},
    .DAT_004bbe60 = {0x64dd4d00, 0x1900f3ff, 0xfcbfe0ff, 0x08000000, 0x0000d0ff, 0x6ff5ff03, 0x000020ff},
    .DAT_004bbe80 = 523256.0f,
    .DAT_004bbe84 = {0x1c00f0ff, 0xf9efb0ff, 0x0d000000, 0x000080ff, 0x9ff2ff06, 0x000000fd},
    .DAT_004bbea0 = {0x1aff8f00, 0x0e00c0ff, 0xf6ff82ff},
    .DAT_004bbeac = 0.5f,
    .DAT_004bbeb0 = {0x000040ff, 0xcfd0ff09, 0x000000fa},
    .DAT_004bbec0 = {0x0dfcaf00, 0x0f0090ff, 0xf2ff56ff, 0x8f000000, 0x000000fd, 0xffa1ff0b, 0x000010f7},
    .DAT_004bbee0 = {0x5ffcbf00, 0x0f0051ff, 0xc0ff6bff, 0xdf000000, 0x000000f8, 0xffa6ff0c, 0x000000f2},
    .DAT_004bbf00 = {0xffffbf00, 0x0f0000fc, 0x60ffffff, 0xff040000, 0x000000f3, 0xffffff0c, 0x000000a0},
    .DAT_004bbf20 = {0xffff6f00, 0x0c0000e3, 0x00faffff, 0xff090000, 0x000000c0, 0xfdffff08, 0x00000020},
    .DAT_004bbf40 = {0xfbef0800, 0x03000030, 0x0070fdcf, 0xbb0a0000, 0x00000060, 0xa2feaf01},
    .DAT_004bbf60 = 0x10120000,
    .DAT_004bbf68 = 0x00002002,
    .DAT_004bbf74 = 0x00210100,
    .DAT_004bbfa0 = {0x02000000, 0x0030da9d, 0x5b000000, 0x000060dc},
    .DAT_004bbfc0 = {0x4e000000, 0x00e1ffff, 0xff080000, 0x0000f6ff},
    .DAT_004bbfe0 = {0xdf010000, 0x00f6ffff, 0xff5f0000, 0x0000fbff},
    .DAT_004bc000 = {0xff070000, 0x00f7efe7, 0xfacf0000, 0x0000fdaf},
    .DAT_004bc020 = {0xff0b0000, 0x00f7ffa1, 0xf4ff0101, 0x0000fc8f},
    .DAT_004bc040 = {0xff1f0000, 0x00f4ff73, 0xe1ff0501, 0x0000fabf},
    .DAT_004bc060 = {0xff4f0000, 0x00f1ff46, 0xc0ff0a00, 0x0000f8ef},
    .DAT_004bc080 = {0xff7f0000, 0x00d0ff19, 0x93ff0d00, 0x0000f4ff, 0x00008138},
    .DAT_004bc0a0 = {0xfcaf0000, 0x00a1ff0c, 0x66ff1f00, 0x0100f1ff, 0x0000e1af},
    .DAT_004bc0c0 = {0xf9df0000, 0x0071ff1f, 0x39ff3f00, 0x0000d0ff, 0x0000b0df},
    .DAT_004bc0e0 = {0xfaff0000, 0x0040ff7f, 0x0cfe7f00, 0x0000a0ff, 0x000090ff},
    .DAT_004bc100 = {0xffff0100, 0x0010ffff, 0x1efbbf00, 0x010081ff, 0x000040aa},
    .DAT_004bc120 = {0xffef0000, 0x0000fcef, 0x3ff8ef00, 0x000050ff},
    .DAT_004bc140 = {0xe86e0000, 0x0010f9cf, 0x6ff5ff01, 0x000020ff},
    .DAT_004bc160 = {0x11010000, 0x0010f6ff, 0x9ff2ff05, 0x000000fd},
    .DAT_004bc180 = {0x44aa1a00, 0x0000f3ff, 0xcfe0ff08, 0x000000fa},
    .DAT_004bc1a0 = {0x37ff3f00, 0x0000e0ff, 0xffb1ff0a, 0x270000f6, 0x00000082},
    .DAT_004bc1c0 = {0x4cff4f00, 0x000090ff, 0xffa7ff0b, 0x8f0000f1, 0x000000f2},
    .DAT_004bc1e0 = {0xffff4f00, 0x000030ff, 0xffffff0a, 0xbf000090, 0x000000d0},
    .DAT_004bc200 = {0xffff1e00, 0x000000f6, 0xfcffff06, 0xef000010, 0x000000b0},
    .DAT_004bc220 = {0xfcef0500, 0x00000050, 0xa1ff9f00, 0xbb000001, 0x00000060},
    .DAT_004bc240 = 0x20020000,
    .DAT_004bc248 = 0x00210100,
    .DAT_004bc640 = {
        0x10440100, 0x44440400, 0x15000000, 0x14003065, 0x00004244, 0x41444401, 0x44441400,
        0x00000020, 0x80ff0800, 0xcffb0e00, 0xef0600d1, 0x3f00f5bc, 0x00b2dffc, 0xc3ccfe06,
        0xccfc3f00, 0x00000040, 0xe1dd2f00, 0x3ff30e00, 0xf22f00e1, 0x3f002200, 0x00fd06c0,
        0x3044fb06, 0x33d33f00,
    },
    .DAT_004bc6a0 = {0xf8579f00, 0xeffe0e00, 0xc04f00b2},
    .DAT_004bc6ac = 0.5f,
    .DAT_004bc6b0 = {
        0x20ef00c0, 0xb0ddff06, 0xeefe3f00, 0x00000020, 0xfeddff02, 0x08f10e20, 0xe22f00f9,
        0x3f002200, 0x00fd06c0, 0x0000f906, 0x00c03f00,
    },
    .DAT_004bc6e0 = 0x8f33f809,
    .DAT_004bc6e4 = -0.490345f,
    .DAT_004bc6e8 = {0xfe0600e4, 0x3f00f5ab, 0x00c2cffc, 0xc2bbfe06, 0x00c03f00},
    .DAT_004bc700 = {0x15005005, 0x44550540, 0x15000010, 0x15003066, 0x00004354, 0x51555502, 0x00400500},
    .DAT_004bc780 = {0x53660200, 0x00410300, 0x44011034, 0x34002044, 0x30140044},
    .DAT_004bc794 = 513.047f,
    .DAT_004bc798 = {
        0x14000000, 0x30240041, 0xbeda9f01, 0x00f50a80, 0xbf0140bf, 0x8c0030fc, 0xd02f00ff,
        0xef00d24f, 0x3f000010, 0xd0df01f9, 0x0100fb07, 0x44f80a30, 0x0d0040cf, 0x000000f2,
        0xd62f00ff, 0xef0010fb, 0x3f000010, 0xd0ff48ef, 0xbb0bf60a, 0xddfe0a60, 0x0d0040ff,
        0x000000f2, 0xff2f00ff, 0xef0000f4, 0x3f000010, 0xd08fdfbb, 0xaf04fa07, 0x00f50a80,
        0x0d0040bf, 0x010000f2, 0xe62f00ff, 0xef0030fe, 0x3f000010, 0xd02ffba3, 0xcfd9af01,
        0x00f50a80, 0xaf0240bf, 0x9c0840fb, 0xd02f00fa, 0xef00e44e, 0x3f00b7cb, 0xd02f00a0,
        0x63660300, 0x00510310, 0x55001045, 0x65041055, 0x40040030, 0x34004302, 0x15004344,
        0x40050040,
    },
    .DAT_004bc8c0 = {0x04204401, 0x25000021, 0x00001054},
    .DAT_004bc8cc = "DD ",
    .DAT_004bc8d0 = 0x30550300,
    .DAT_004bc8d4 = 592.0f,
    .DAT_004bc8d8 = 0x00000042,
    .DAT_004bc8dc = "Fd ",
    .DAT_004bc8e0 = {
        0x0dc1ff03, 0xfc090094, 0x0200e5ae, 0x10facdee, 0xedbabf01, 0xdb6f0030, 0x2d0090df,
        0x00c0adea, 0x0dfbfe03, 0xb06f0094, 0x0220ee02, 0x30ee00ec, 0x4f00e807, 0x906f00d0,
        0x7f00e03f, 0x002020d5, 0xad7ffa03, 0x809f0094, 0x0230be00, 0x10fa9bee, 0x0e00e308,
        0xec6f00f2, 0x1a0050ee, 0x0070feff, 0xfe09fa03, 0xa06f0094, 0x0220ee01, 0x004087ed,
        0x4f00e707, 0xb66f00d0, 0x210030fe, 0x00f07f13, 0xbe00fa03, 0xfc0a0094, 0x0200f6ae,
        0x000000ec, 0xeebabf01, 0x906f0040, 0x8e00e44f, 0x0090bfba, 0x15005300, 0x36000031,
        0x00002055, 0x00000044, 0xe37f0400, 0x30250020, 0x14005403, 0x00006266,
    },
    .DAT_004bc9b0 = {0xab060000, 0x00000090},
    .DAT_004bca00 = {
        0x44444401, 0x00420220, 0x42012024, 0x00320200, 0x20130033, 0x31033003, 0x33002300,
        0x00400400, 0xccffcc04, 0x00f80760, 0xfc03608f, 0x00c13f00, 0xa0df10ee, 0xf80aa04f,
        0x8e00f709, 0x00908f50, 0x10ef0000, 0x00f80700, 0xaf00609f, 0x00609f50, 0xf1ff649f,
        0xbf01509f, 0x1d0080df, 0x0000fbe8, 0x10ef0000, 0x00f80700, 0x3f00609f, 0x0000fdc2,
        0xf6f7a94f, 0x2e0000ee, 0x030000fd, 0x0000d1ff, 0x10ef0000, 0x00f90600, 0x0a00609f,
        0x0000f6fd, 0xeea1ee0d, 0xbf0100f9, 0x000090cf, 0x000060af, 0x10ef0000, 0xabdf0200,
        0x030010fd, 0x0000d0ff, 0x9f50ff08, 0xf60b00f4, 0x0000f80b, 0x0000609f, 0x00550000,
        0x76150000, 0x00000040, 0x00002055, 0x25005501, 0x40050050, 0x00005501, 0x00001035,
    },
    .DAT_004bcb40 = 0x44444401,
    .DAT_004bcb4c = 32.75f,
    .DAT_004bcb50 = {0x52560200, 0x65040000, 0x52010020},
    .DAT_004bcb60 = 0xfececc01,
    .DAT_004bcb6c = {0xf50b0000, 0xfeba0b00, 0xbdcf0030, 0xf79d00f5},
    .DAT_004bcb80 = {0xe44e0000, 0x00903d00, 0x0000c00d, 0xf50a0000, 0xaf000000, 0x03fb0550, 0xf76a00fd},
    .DAT_004bcba0 = {0x30fd0500, 0x00602900, 0x3a008008, 0xf40970bb, 0xe75b0000, 0x02fa0600, 0xf70700fe},
    .DAT_004bcbc0 = {0x00d27f00, 0x00200300, 0x26003102, 0xb2063066, 0x306c0000, 0x03fb0500, 0xf70700fc},
    .DAT_004bcbe0 = -0.026855f,
    .DAT_004bcbe4 = {0x00a04f00, 0x0000c01e, 0xf4070000},
    .DAT_004bcbf0 = 3.65625f,
    .DAT_004bcbf4 = {
        0xadcf0100, 0xfdac00f6, 0x000000a1, 0x55555501, 0x00301500, 0x0000305f, 0x51030000,
        0x20350000, 0x66040000, 0x55550020, 0x00000050,
    },
    .DAT_004bcc80 = {0x00525602, 0x10654601},
    .DAT_004bcc88 = {512.0f, 592.001f},
    .DAT_004bcc90 = {
        0x00001044, 0x02006346, 0x00424444, 0x00407604, 0x60efcb0b, 0xe1bfeb07, 0xff1a0000,
        0xec4f0030, 0x3d0030cc, 0x0500a6ea, 0x00f9cecc, 0x00faaaaf, 0xa06f0001, 0xe13e0201,
        0xbfba0100, 0xc53f0030, 0xdf000041, 0x00005176, 0x00e22e00, 0x00ed73df, 0x30de0200,
        0x80ef0b00, 0xbf912c00, 0xbc3c0040, 0xff0032fe, 0x0000fd9b, 0x0040cf01, 0x00f7ef5f,
        0x00b27f01, 0xf50b0001, 0xffff7f00, 0x001000f4, 0xfe00719f, 0x0030df00, 0x0000f70a,
        0x00ef03fd, 0xc0bbff0d, 0xd2bfca0a, 0xbf110100, 0xbb7d0050, 0x8f0020fd, 0x0000faba,
        0x0000b07f, 0x00fa99af, 0x50555505, 0x10655702, 0x35000000, 0x76150010, 0x03000050,
        0x00004066, 0x00001055, 0x00417715,
    },
    .DAT_004bcdc0 = 0x10651500,
    .DAT_004bcde0 = {0xe29eed03, 0x5d000000, 0x5d0000d5, 0x000000dd, 0x00d5500d, 0x005dd005},
    .DAT_004bce00 = {0xf807f609, 0xd0050000, 0xd005500d, 0x0000000d, 0x00500dd5, 0xd0055d00},
    .DAT_004bce20 = {0xfa8cfe06, 0x5d000000, 0x0d0000d5, 0x0d0000dd, 0x0000d550, 0x5dd00500},
    .DAT_004bce40 = 0xf66b4700,
    .DAT_004bce50 = {0x00500dd5, 0xd0055d00},
    .DAT_004bce60 = {0x90cfaa01, 0xdd000000, 0xdd0000dd, 0x000000dd, 0x00d5500d, 0x005dd005},
    .DAT_004bce80 = 0x00526600,
    .DAT_004bcf00 = {0x50ff0500, 0x0f0000f5, 0x00000090, 0x00f90000, 0xf6060000},
    .DAT_004bcf20 = {0xff550f00, 0x00000050, 0x000000f9, 0x00900f00, 0x6f6f0000, 0x00000060, 0x00600ee6},
    .DAT_004bd0c4 = 528.0f,
    .DAT_004bd0c8 = {0x00000040, 0x50040000, 0x00007101, 0x04350000, 0x00000030},
    .DAT_004bd0e4 = {0xfb040000, 0x000010f4, 0x501e0000, 0x0000d700, 0x0cfd0300, 0x000000f3},
    .DAT_004bd104 = {0xf3040000, 0x000010fb, 0x005d0000, 0x00007d00, 0x3f5f0000, 0x00000050, 0x0000300f},
    .DAT_004bd124 = {0xfe040000, 0x000020fb, 0x00d70000, 0x00501e00, 0xe7475700, 0x00005047, 0x0000300f},
    .DAT_004bd144 = {0xf1040000, 0x0000908f, 0x00e10500, 0x00d00700, 0xfbdb7f00, 0x370070df, 0x0050977f},
    .DAT_004bd164 = {
        0xfb040000, 0x000040e4, 0x00700d00, 0x00f30100, 0x9d1d1000, 0x5b001010, 0x0090dbbf,
        0x635f0100, 0xf5050000, 0x00000041, 0x00105e00, 0x009c0000, 0x0ede0100, 0x000000d1,
        0x0000300f, 0xf0050000, 0xf4040000,
    },
    .DAT_004bd1ac = {0x0000c800, 0x201f0000, 0x08c90100, 0x000000c2, 0x0000300f, 0x50ff0000},
    .DAT_004bd1c4 = 2.0f,
    .DAT_004bd1cc = {0x0000f103, 0x900c0000, 0x01000000},
    .DAT_004bd1dc = 0x00001003,
    .DAT_004bd640 = {
        0x00000200, 0x00101200, 0x10120000, 0x00210000, 0x10220100, 0x22020000, 0x02000000,
        0x00000020, 0x00606f00, 0x20dd7f00, 0xd3dd0300, 0xe9ee0000, 0xa0fe0900, 0xee4f0000,
        0x9e020000, 0x000000cd, 0x00b0bd00, 0x204e7c00, 0x21a00a00, 0x2ee50000, 0x30c50950,
    },
    .DAT_004bd694 = 207.0f,
    .DAT_004bd698 = {
        0xf2030000, 0x00000003, 0x00f2f502, 0x40bd7f00, 0x00700c00, 0x0ce50000, 0x60ea0970,
        0xca4f0000, 0xe2060000, 0x000000ee, 0x00e7fd07, 0x702d7c00, 0x52c20900, 0x5ee70000,
        0x10b20940, 0x004f0000, 0xf5020000, 0x0000005f,
    },
    .DAT_004bd6e0 = "\tPi",
    .DAT_004bd6e4 = {0x20ca6d00, 0xc2be0200, 0xb6bc0000, 0x90dd0800, 0x003c0000, 0x6d000000, 0x000000db},
    .DAT_004bd760 = {
        0x00200200, 0x10120000, 0x12000000, 0x12000000, 0x00000010, 0x00001012, 0x00102202,
        0x00111001, 0x10db8e00, 0xec8f0000, 0xed060010, 0x6f0000c2, 0x040030de, 0x0000d6dc,
        0x00b0fe5e, 0x00f9f008, 0x600df302, 0x2f8e0000, 0x500e0060, 0x6e0000c8, 0x0900700d,
        0x000021c4, 0x0000f500, 0x00f9f008, 0x800af104, 0xcd8f0000, 0x300f0040, 0x6f0000ba,
        0x030010ed, 0x0000d2cf, 0x0000f500, 0x00f9f008, 0x502ef601,
    },
    .DAT_004bd7e4 = 17.75f,
    .DAT_004bd7e8 = {
        0x710e0000, 0x6e0000c7, 0x0400206e, 0x0000f533, 0x0000f500, 0x00f8f107, 0x00e95c00,
        0x00780000, 0xcf040000, 0x590000b0, 0x06009009, 0x000090dd, 0x0000a400, 0x00b2be02,
    },
    .DAT_004bd828 = {0x0b000000, 0x000000c6},
    .DAT_004bd8ac = {0x00000100, 0x00200200, 0x00430100, 0x00200500},
    .DAT_004bd8cc = {0x00600f00, 0x00f66c00, 0x00d20400, 0x00e10400, 0x200c0000, 0x0000e202, 0x0000900f},
    .DAT_004bd8ec = {
        0x00600f00, 0x00a90000, 0x00c00900, 0x00e50000, 0x105e0000, 0x00007101, 0x00005004,
        0x00c2cc03, 0x00500f00, 0x00b20800, 0x00c00b00, 0x00e70000, 0x00d50000,
    },
    .DAT_004bd928 = 0x00202201,
    .DAT_004bd934 = {0x00c00800, 0x00e40000, 0x00e10500, 0x0000d203, 0x0000700f},
    .DAT_004bd94c = {0x00500b00, 0x00600a00, 0x00b40200, 0x00a00700, 0x00500a00},
    .DAT_004bd964 = 0x0000100a,
    .DAT_004bd978 = 0x00000100,
    .DAT_004bd9c0 = {
        0x00111001, 0x00201200, 0x00210100, 0x01120000, 0x10010010, 0x10000000, 0x01000100,
        0x00000220, 0x00d6600d, 0x00d19f00, 0x00f70b00, 0x2d8c0000, 0xa0080050, 0xde000000,
        0x06005d44, 0x00004ef6, 0x00e6950d, 0x00400e00, 0x00c70000, 0xb87f0000, 0xa0080000,
        0xdf000000, 0x0600fdc4, 0x00006efe, 0x00f6da0d, 0x00400e00, 0x00c70000, 0xf47f0000,
        0xa0080000, 0xdc000000, 0x0600dddd, 0x0000deca, 0x00d6600d, 0x00621e00, 0x00d60200,
        0x8d7f0000, 0xb2080010, 0xd2000020, 0x06008dbc, 0x0000fec2, 0x00b4400b, 0x00c79d00,
        0x00b10e00, 0x1b690000, 0xdc070070, 0xd00000a0, 0x05002d22, 0x00007b90,
    },
    .DAT_004bdae0 = {0x10010000, 0x21000001, 0x01200001, 0x00000210, 0x00100121, 0x00102201},
    .DAT_004bdb00 = {0xa0090000, 0x9900007b, 0x05d0652f, 0x0000aae2, 0x00800b8c, 0x00d0ef0a},
    .DAT_004bdb20 = {0xe1040000, 0x6c0000c6, 0x00a0a85f, 0x0000d19d, 0x0010ad1e, 0x00702e00},
    .DAT_004bdb40 = {0xd7000000, 0x2f0000f2, 0x0060dba9, 0x0000904f, 0x0000f606, 0x0000ba00},
    .DAT_004bdb60 = {0x8f000000, 0x0d0000a0, 0x0020dff3, 0x0000e3ca, 0x0000f202, 0x0020e409},
    .DAT_004bdb80 = 0.03125f,
    .DAT_004bdb84 = {0x08000050, 0x05008ab0, 0x000089b0, 0x0000d201, 0x00d0dd0b},
    .DAT_004bdc20 = {0x00306b01, 0x0060cc08, 0x0040cc4c, 0x00604d00, 0x00c6cc03, 0x10ca3b00, 0x10ccdd03},
    .DAT_004bdc40 = {0x0030ed05, 0x00e15e4d, 0x00907e11, 0x0080ef03, 0x0010e707, 0x2002dc01, 0x00ea5702},
    .DAT_004bdc60 = {0x0030ae00, 0x00a03e00, 0x0050de04, 0x00903f1b, 0x00a6ec06, 0x30d9de02, 0x00e20600},
    .DAT_004bdc80 = {0x0040ae00, 0x0020eb06, 0x00b06e25, 0x00e39f2e, 0x00ea3301, 0x803ed802, 0x00902e00},
    .DAT_004bdca0 = {0x00b2ee03, 0x00c1ed5e, 0x0070be6e, 0x00a17f04, 0x00d7aa06, 0x308d9c00, 0x00606e00},
    .DAT_004bdd4c = {0x02020000, 0x00000010},
    .DAT_004bdd60 = {0x00a3bb05, 0x00b69a01, 0x00c64a00, 0xeaedff00, 0x080000ed, 0x0000e8ed, 0x00e8ed08},
    .DAT_004bdd80 = {0x00a7e20e, 0x209ee306, 0x505c9202, 0xfa1d7e00, 0x5d0000fd},
    .DAT_004bdd94 = "@MP",
    .DAT_004bdd98 = 0x500d005d,
    .DAT_004bdda0 = {0x00e6ed0b, 0x50ceea04, 0xa008e503, 0x9f0d5e00, 0xd100008d, 0x00d0516f, 0xd1d0eed1},
    .DAT_004bddc0 = {0x10bbb30d, 0x20be4300, 0x7009c602, 0x590d5e00, 0xc000005d, 0x00c000f0, 0xc0b0d1c0},
    .DAT_004bdde0 = {0x00f6ff03, 0x00d7cf02, 0x10db6c00},
    .DAT_004bddf0 = {0xd0000000, 0x00d000f0, 0xd040cdd0},
    .DAT_004bde10 = {0xd0000000, 0x00d0506f, 0xd0d0d2d0},
    .DAT_004bde30 = 0x5d000000,
    .DAT_004bde34 = "@MP",
    .DAT_004bde38 = 0x5000405d,
    .DAT_004bde50 = {0x08000000, 0x0000e8ed, 0x00e8ed08},
    .DAT_004bdea0 = {0x50dd0500, 0xd0dd0500, 0xd5000000, 0x5d00500d, 0x0000d005},
    .DAT_004bdec0 = {0xd5005d00, 0xd0005d00, 0x500d0000, 0x050000d5, 0x00005dd0},
    .DAT_004bdee0 = {0x50dd0500, 0xd0dd0000, 0x0dd50000, 0x00000050, 0x00d0055d},
    .DAT_004bdf08 = {0x500d0000, 0x050000d5, 0x00005dd0},
    .DAT_004bdf20 = {0xd0dd0d00, 0xd0dd0d00, 0xd5000000, 0x5d00500d, 0x0000d005},
    .DAT_004bdfe0 = {0x5d5d0000, 0x00d50550, 0xd5050000, 0x505d0000},
    .DAT_004be000 = {0xd5d50500, 0x505d0000, 0x505d0000, 0xd5d50500, 0xd0d50000},
    .DAT_004be038 = 0x10120000,
    .DAT_004be058 = {0xd57f0000, 0x00000020},
    .DAT_004be078 = {0x4e7c0000, 0x00000020},
    .DAT_004be098 = -9.49949e-07f,
    .DAT_004be09c = 0x00000040,
    .DAT_004be0b8 = {0x2d7c0000, 0x00000070},
    .DAT_004be0d8 = {0xca6d0000, 0x00000020},
    .DAT_004be0f4 = {0x505d0000, 0x500d0000},
    .DAT_004be114 = {0xd5550000, 0x500d0000},
    .DAT_004be134 = 0x50dd0500,
    .DAT_004be620 = 0x00070000,
    .DAT_004be628 = {0xffffffff, 0x000a0007, 0x00030000},
    .DAT_004be638 = {0x0020001f, 0x000f0002, 0x00060001, 0xfffb0008, 0x00480018, 0x00050007, 0x00200000},
    .DAT_004be658 = {0x00700000, 0x00030020},
    .DAT_004be668 = {0x0047003d, 0x00100003, 0x00080000},
    .DAT_004be678 = {0xffffffff, 0x000fffff, 0x00080000},
    .DAT_004be688 = {0xffffffff, 0x000fffff, 0x00060001, 0xfffb0008, 0x00480018, 0x00050007, 0x00050000},
    .DAT_004be6a8 = {0x0063002d, 0x000f0004, 0x00050000},
    .DAT_004be6b8 = {0x00630032, 0x000f0004, 0x00010000, 0x0000fffb, 0x002f0030, 0x00010002, 0x00080000},
    .DAT_004be6d8 = {
        0xffffffff, 0x000fffff, 0x00040000, 0x0000fff9, 0x0025001f, 0x00050004, 0x00080001,
        0xffff0006, 0x00320014, 0x00140008, 0x00040002, 0x0000fff9, 0x0014003b, 0x00090003,
        0x00060002, 0x00020004, 0x000f0035, 0x000f000a, 0x000b0002, 0x00000007,
    },
    .DAT_004be728 = (char*)0x004b0010, /* a glyph (u=16, v=75: the digit 0), not a pointer to "czech" */
    .DAT_004be72c = {
        0x0017000d, 0x000b0002, 0xffff0007, 0x001d0001, 0x0017000a, 0x000b0002, 0x00000007,
        0x001d000d, 0x0017000c, 0x000b0002, 0x00000007, 0x001d001a, 0x0017000d, 0x000b0002,
        0x00000007, 0x001d0027, 0x0017000d, 0x000b0002, 0x00000007, 0x00340001, 0x0017000d,
        0x000b0002, 0x00000007, 0x0034000e, 0x0017000e, 0x000b0002, 0xffff0007, 0x0034001c,
        0x0017000c, 0x000b0002, 0x00000007, 0x00340028, 0x0017000d, 0x000b0002, 0x00000007,
        0x004b0002, 0x0017000c, 0x000b0002, 0x00000007, 0x004b001d, 0x00170007, 0x00040000,
        0x00010000, 0x0020001f, 0x000a0004, 0x00080000, 0x0000fffd, 0x00470034, 0x000c0007,
        0x00080000,
    },
    .DAT_004be7f8 = {
        0xffffffff, 0x000f0007, 0x00080000, 0x0000fffd, 0x00470034, 0x000c0007, 0x00110001,
        0xffff0007, 0x002f002a, 0x0015000d, 0x00080000,
    },
    .DAT_004be828 = {
        0xffffffff, 0x000fffff, 0x000b0000, 0x00000007, 0x00010001, 0x0016000d, 0x000c0000,
        0x00000007, 0x00010010, 0x0016000f, 0x000b0000, 0x00000007, 0x00010021, 0x0016000e,
        0x000c0000, 0x00000007, 0x00010031, 0x0016000e, 0x00090000, 0x00000007, 0x00180001,
        0x0016000d, 0x00090000, 0x00000007, 0x00180010, 0x0016000d, 0x000b0000, 0x00000007,
        0x0018001f, 0x0016000e, 0x000b0000, 0x00000007, 0x0018002f, 0x0016000f, 0x00060000,
        0x00000007, 0x002f0001, 0x0016000a, 0x00070000, 0x00000007, 0x002f000d, 0x0016000c,
        0x000b0000, 0x00000007, 0x002f001b, 0x00160010, 0x00080000, 0x00000007, 0x002f002e,
        0x0016000a, 0x000e0000, 0x00000007, 0x00460001, 0x00160012, 0x000b0000, 0x00000007,
        0x00460015, 0x0016000f, 0x000b0000, 0x00000007, 0x00460026, 0x0016000e, 0x000a0000,
        0x00000007, 0x005d0001, 0x0016000d, 0x000b0000, 0x00000007, 0x005d0011, 0x0019000e,
        0x000b0000, 0x00000007, 0x005d0021, 0x0016000f, 0x000b0000, 0x00000007, 0x005d0032,
        0x0016000d, 0x000a0001, 0xfffe0007, 0x00000001, 0x0016000c, 0x000b0001, 0x00000007,
        0x00000010, 0x0016000f, 0x000b0001, 0xffff0007, 0x00000021, 0x0016000e, 0x00110001,
        0xffff0007, 0x00180001, 0x00160014, 0x000b0001, 0x00000007, 0x00180017, 0x0016000f,
        0x000a0001, 0x00000007, 0x00180028, 0x0016000c, 0x00090001, 0x00000007, 0x00000031,
        0x0016000d, 0x00080000,
    },
    .DAT_004be9d8 = {0xffffffff, 0x000fffff, 0x00080000},
    .DAT_004be9e8 = {0xffffffff, 0x000fffff, 0x00050001},
    .DAT_004be9f8 = {0xffffffff, 0x000a0007, 0x00040001},
    .DAT_004bea08 = {0x0029001d, 0x00070003, 0x00070001},
    .DAT_004bea18 = {
        0x000b002e, 0x00070006, 0x000c0001, 0x00000008, 0x006b001f, 0x000c000c, 0x000c0001,
        0x00000008, 0x006b002d, 0x000c000c, 0x000e0001, 0xffff0007, 0x002f002a, 0x0015000d,
        0x00000001, 0xfff8000c, 0x00480007, 0x00050007, 0x00000001, 0xfff8000c, 0x00480018,
        0x00050007, 0x00000001, 0xfff9000c, 0x00530016, 0x00050009, 0x00000001, 0xfff8000b,
        0x00540006, 0x0004000a, 0x00000001, 0xfff9000d, 0x00470026, 0x0006000a, 0x00000001,
        0xfffefff3, 0x00510031, 0x00070008, 0x00140001, 0x00000007, 0x00590003, 0x00170014,
        0x00110001, 0x00000007, 0x00580019, 0x00110011, 0x00110001, 0x00000007, 0x0058002c,
        0x00110012, 0x000a0000,
    },
    .DAT_004beae8 = {0xffffffff, 0x000fffff, 0x00030000},
    .DAT_004beaf8 = {0x0063001f, 0x000f0002, 0x00080000},
    .DAT_004beb08 = {0xffffffff, 0x000fffff, 0x00200000},
    .DAT_004beb18 = {0x00700000, 0x00030020},
    .DAT_004beb28 = {0x0047003d, 0x00100003, 0x00080000},
    .DAT_004beb38 = {0xffffffff, 0x000fffff, 0x00080000},
    .DAT_004beb48 = {0xffffffff, 0x000fffff, 0x00030000, 0x00000005, 0x00630025, 0x000f0002, 0x00050000},
    .DAT_004beb68 = {0x0063002d, 0x000f0004, 0x00050000},
    .DAT_004beb78 = {0x00630032, 0x000f0004, 0x00010000, 0x0000fffb, 0x002f0030, 0x00010002, 0x00080000},
    .DAT_004beb98 = {0xffffffff, 0x000fffff, 0x00040000, 0x0000fff9, 0x00140038, 0x00090003, 0x00040000},
    .DAT_004bebb8 = {0x000f0031, 0x000e0004, 0x00040000, 0x0000fff9, 0x0014003b, 0x00090003, 0x000a0000},
    .DAT_004bebd8 = {0x00630037, 0x000f0009, 0x000b0000, 0x00000007},
    .DAT_004bebe8 = (char*)0x004b0010, /* a glyph (u=16, v=75: the digit 0), not a pointer to "czech" */
    .DAT_004bebec = {
        0x0017000d, 0x000b0000, 0xffff0007, 0x001d0001, 0x0017000a, 0x000b0000, 0x00000007,
        0x001d000d, 0x0017000c, 0x000b0000, 0x00000007, 0x001d001a, 0x0017000d, 0x000b0000,
        0x00000007, 0x001d0027, 0x0017000d, 0x000b0000, 0x00000007, 0x00340001, 0x0017000d,
        0x000b0000, 0x00000007, 0x0034000e, 0x0017000e, 0x000b0000, 0xffff0007, 0x0034001c,
        0x0017000c, 0x000b0000, 0x00000007, 0x00340028, 0x0017000d, 0x000b0000, 0x00000007,
        0x004b0002, 0x0017000c, 0x000b0000, 0x00000007, 0x004b001d, 0x00170007, 0x00050000,
    },
    .DAT_004bec98 = {0xffffffff, 0x000fffff, 0x00030000},
    .DAT_004beca8 = {0x0063001f, 0x000f0002, 0x00080000},
    .DAT_004becb8 = {0xffffffff, 0x000fffff, 0x00200000},
    .DAT_004becc8 = {0x00700000, 0x00030020},
    .DAT_004becd8 = {0x0047003d, 0x00100003, 0x00080000},
    .DAT_004bece8 = {0xffffffff, 0x000fffff, 0x00080000},
    .DAT_004becf8 = {0xffffffff, 0x000fffff, 0x00030000, 0x00000005, 0x00630025, 0x000f0002, 0x00050000},
    .DAT_004bed18 = {0x0063002d, 0x000f0004, 0x00050000},
    .DAT_004bed28 = {0x00630032, 0x000f0004, 0x00010000, 0x0000fffb, 0x002f0030, 0x00010002, 0x00080000},
    .DAT_004bed48 = {0xffffffff, 0x000fffff, 0x00040000, 0x0000fff9, 0x00140038, 0x00090003, 0x00040000},
    .DAT_004bed68 = {
        0x000f0031, 0x000e0004, 0x00030000, 0x0001fff6, 0x0019002a, 0x00040005, 0x00060000,
        0x0002ffff, 0x000f0035, 0x000f000a, 0x00080000,
    },
    .DAT_004bed98 = {0x000f0020, 0x000e000a, 0x00080000, 0xffff0000, 0x00010001, 0x000e0008, 0x00080000},
    .DAT_004bedb8 = {0x00010009, 0x000e000a, 0x00080000},
    .DAT_004bedc8 = {0x00010013, 0x000e000a, 0x00080000},
    .DAT_004bedd8 = {0x0001001d, 0x000e000a, 0x00080000},
    .DAT_004bede8 = {0x00010027, 0x000e000a, 0x00080000},
    .DAT_004bedf8 = {0x00010031, 0x000e000a, 0x00080000, 0x00010000, 0x000f0001, 0x000e000a, 0x00080000},
    .DAT_004bee18 = {0x000f000b, 0x000e000a, 0x00080000},
    .DAT_004bee28 = {0x000f0016, 0x000e000a, 0x00030000, 0x00010000, 0x000f002a, 0x000e0005, 0x00050000},
    .DAT_004bee48 = {0xffffffff, 0x000a0007, 0x00040000},
    .DAT_004bee58 = {0x0029001d, 0x00070003, 0x00040000},
    .DAT_004bee68 = {0x002e0010, 0x00070003, 0x00200000},
    .DAT_004bee78 = {0x00700000, 0x00030020},
    .DAT_004bee88 = {0x0047003d, 0x00100003, 0x00080000},
    .DAT_004bee98 = {0xffffffff, 0x000fffff, 0x00080000},
    .DAT_004beea8 = {0xffffffff, 0x000fffff, 0x00040000},
    .DAT_004beeb8 = {0x002e0010, 0x00070003, 0x00050000},
    .DAT_004beec8 = {0x0063002d, 0x000f0004, 0x00050000},
    .DAT_004beed8 = {
        0x00630032, 0x000f0004, 0x000b0000, 0x00000002, 0x00540029, 0x000b000b, 0x00090000,
        0x00000002, 0x00540035, 0x000b0009, 0x00040000, 0x0000fffd, 0x002e0010, 0x00020003,
        0x00060000, 0x0001fffd, 0x00200023, 0x00020005, 0x00030000, 0x0000fffb, 0x002b0011,
        0x00020002, 0x00080000, 0x00000002, 0x00540018, 0x000b0008, 0x00080000,
    },
    .DAT_004bef48 = {0x0029002b, 0x00070007, 0x00080000, 0xffff0000, 0x00290034, 0x00070007, 0x00080000},
    .DAT_004bef68 = {0x00330001, 0x00070007, 0x00080000},
    .DAT_004bef78 = {0x00330009, 0x00070007, 0x00080000},
    .DAT_004bef88 = {0x00330012, 0x00070007, 0x00080000},
    .DAT_004bef98 = {0x0033001c, 0x00070007, 0x00080000},
    .DAT_004befa8 = {0x00330026, 0x00070007, 0x00080000},
    .DAT_004befb8 = {0x0033002f, 0x00070007, 0x00080000},
    .DAT_004befc8 = {0x00330038, 0x00070007, 0x00080000},
    .DAT_004befd8 = {
        0x003d0001, 0x00070007, 0x00040000, 0x0001ffff, 0x002b000a, 0x00050003, 0x00040000,
        0x0001fffe, 0x002b0010, 0x00050003, 0x00080000, 0x0000fffd, 0x00470034, 0x000c0007,
        0x00080000,
    },
    .DAT_004bf018 = {0xffffffff, 0x000f0007, 0x00080000, 0x0000fffd, 0x00470034, 0x000c0007, 0x00070000},
    .DAT_004bf038 = {0x00290023, 0x00070006, 0x00080000},
    .DAT_004bf048 = {0xffffffff, 0x000fffff, 0x00090000},
    .DAT_004bf058 = {0x00010001, 0x00070008, 0x00080000},
    .DAT_004bf068 = {0x0001000b, 0x00070007, 0x00090000},
    .DAT_004bf078 = {0x00010014, 0x00070008, 0x00090000},
    .DAT_004bf088 = {0x0001001e, 0x00070008, 0x00070000},
    .DAT_004bf098 = {0x00010029, 0x00070006, 0x00080000},
    .DAT_004bf0a8 = {0x00010032, 0x00070007, 0x00090000},
    .DAT_004bf0b8 = {0x000b0001, 0x00070008, 0x00090000},
    .DAT_004bf0c8 = {0x000b000b, 0x00070008, 0x00060000},
    .DAT_004bf0d8 = {0x000b0016, 0x00070005, 0x00060000},
    .DAT_004bf0e8 = {0x000b001d, 0x00070005, 0x00090000},
    .DAT_004bf0f8 = {0x000b0024, 0x00070008, 0x00070000},
    .DAT_004bf108 = {0x000b002e, 0x00070006, 0x000a0000},
    .DAT_004bf118 = {0x000b0036, 0x00070009, 0x000a0000},
    .DAT_004bf128 = {0x00150001, 0x00070009, 0x00090000},
    .DAT_004bf138 = {0x0015000c, 0x00070008, 0x00080000},
    .DAT_004bf148 = {0x00150017, 0x00070007, 0x00090000},
    .DAT_004bf158 = {0x00150021, 0x00080008, 0x00090000},
    .DAT_004bf168 = {0x0015002c, 0x00070008, 0x00080000},
    .DAT_004bf178 = {0x00150036, 0x00070007, 0x00090000},
    .DAT_004bf188 = {0x001f0001, 0x00070008, 0x00090000},
    .DAT_004bf198 = {0x001f000b, 0x00070008, 0x00090000},
    .DAT_004bf1a8 = {0x001f0015, 0x00070008, 0x000c0000},
    .DAT_004bf1b8 = {0x001f0020, 0x0007000b, 0x00080000},
    .DAT_004bf1c8 = {0x001f002d, 0x00070007, 0x00080000},
    .DAT_004bf1d8 = {0x001f0036, 0x00070007, 0x00080000},
    .DAT_004bf1e8 = {0x00290001, 0x00070007, 0x00040000},
    .DAT_004bf1f8 = {0x000b0018, 0x00070003, 0x00080000, 0x00000002, 0x00540021, 0x000b0008, 0x00040000},
    .DAT_004bf218 = {0x000b0016, 0x00070003, 0x00050000},
    .DAT_004bf228 = {0xffffffff, 0x000a0007, 0x00040000},
    .DAT_004bf238 = {0x0029001d, 0x00070003, 0x00070000},
    .DAT_004bf248 = {0x000b002e, 0x00070006, 0x00080000},
    .DAT_004bf258 = {0x003d000c, 0x00070008, 0x00070000},
    .DAT_004bf268 = {0x003d0014, 0x00070007, 0x00070000},
    .DAT_004bf278 = {0x00290023, 0x00070006},
    .DAT_004bf284 = {0xffff0003, 0x0046000e, 0x00040005},
    .DAT_004bf294 = {0xffff0003, 0x0046001a, 0x00040005},
    .DAT_004bf2a4 = {0x00000003, 0x00460023, 0x00040007},
    .DAT_004bf2b4 = {0x00000003, 0x00460002, 0x00040009},
    .DAT_004bf2c4 = {0x00000002, 0x0047002f, 0x00030007},
    .DAT_004bf2d4 = {0xfffefffa, 0x005b0003, 0x00040006, 0x00080000, 0x00000001, 0x0054000c, 0x000b0008, 0x00090000},
    .DAT_004bf2f8 = {0x003d001e, 0x00070009, 0x00090000},
    .DAT_004bf308 = {0x003d0028, 0x00070009, 0x00030000},
    .DAT_004bf318 = {0xffffffff, 0x00020005, 0x00040000},
    .DAT_004bf328 = {0x0015001b, 0x00070003, 0x00040000},
    .DAT_004bf338 = {
        0x00190008, 0x00050003, 0x000a0000, 0x00000001, 0x003a001a, 0x00050009, 0x00090000,
        0x00000002, 0x003a0026, 0x00080008, 0x00090000, 0x00000002, 0x003a0030, 0x00080008,
        0x00080000,
    },
    .DAT_004bf378 = {0xffffffff, 0x000fffff, 0x00040000},
    .DAT_004bf388 = {0x00190008, 0x00050003, 0x00050000, 0xffff0000, 0x0015002b, 0x00060004, 0x00050000},
    .DAT_004bf3a8 = {0x00150033, 0x00060004, 0x00010000, 0x0000fffb, 0x002f0030, 0x00010002, 0x00080000},
    .DAT_004bf3c8 = {0xffffffff, 0x000fffff, 0x00040000, 0x0000fffc, 0x00190008, 0x00050003, 0x00040000},
    .DAT_004bf3e8 = {
        0x00150012, 0x00050003, 0x00030000, 0x0000fffc, 0x002b0011, 0x00020002, 0x00060000,
        0xffff0000, 0x0015003b, 0x00050005, 0x00060000,
    },
    .DAT_004bf418 = {0x003a0012, 0x00050005, 0x00060000},
    .DAT_004bf428 = {0x00300001, 0x00050005, 0x00060000},
    .DAT_004bf438 = {0x00300008, 0x00050005, 0x00060000},
    .DAT_004bf448 = {0x00300010, 0x00050005, 0x00060000},
    .DAT_004bf458 = {0x00300019, 0x00050005, 0x00060000},
    .DAT_004bf468 = {0x00300021, 0x00050005, 0x00060000},
    .DAT_004bf478 = {0x0030002a, 0x00050005, 0x00060000},
    .DAT_004bf488 = {0x00300031, 0x00050005, 0x00060000},
    .DAT_004bf498 = {0x003a0001, 0x00050005, 0x00060000},
    .DAT_004bf4a8 = {
        0x003a0009, 0x00050005, 0x00040000, 0xffff0000, 0x00150002, 0x00050003, 0x00040000,
        0xffff0000, 0x00150009, 0x00060003, 0x00080000, 0x0000fffd, 0x00470034, 0x000c0007,
        0x00080000,
    },
    .DAT_004bf4e8 = {0xffffffff, 0x000f0007, 0x00080000, 0x0000fffd, 0x00470034, 0x000c0007, 0x00050000},
    .DAT_004bf508 = {0x00150022, 0x00060004, 0x00080000},
    .DAT_004bf518 = {0xffffffff, 0x000fffff, 0x00060000},
    .DAT_004bf528 = {0x00020001, 0x00050005, 0x00060000},
    .DAT_004bf538 = {0x0002000a, 0x00050005, 0x00050000},
    .DAT_004bf548 = {0x00020013, 0x00050004, 0x00060000},
    .DAT_004bf558 = {0x0002001c, 0x00050005, 0x00050000},
    .DAT_004bf568 = {0x00020023, 0x00050004, 0x00050000},
    .DAT_004bf578 = {0x0002002c, 0x00050004, 0x00060000},
    .DAT_004bf588 = {0x00020035, 0x00050005, 0x00060000},
    .DAT_004bf598 = {0x001e0001, 0x00050005, 0x00050000},
    .DAT_004bf5a8 = {0x001e000a, 0x00050004, 0x00040000},
    .DAT_004bf5b8 = {0x001e0013, 0x00050003, 0x00060000},
    .DAT_004bf5c8 = {0x001e001c, 0x00050005, 0x00050000},
    .DAT_004bf5d8 = {0x001e0025, 0x00050004, 0x00070000},
    .DAT_004bf5e8 = {0x001e002e, 0x00050006, 0x00050000},
    .DAT_004bf5f8 = {0x001e0038, 0x00050005, 0x00060000},
    .DAT_004bf608 = {0x000b0002, 0x00050005, 0x00060000},
    .DAT_004bf618 = {0x000b000c, 0x00050005, 0x00060000},
    .DAT_004bf628 = {0x000b0015, 0x00060005, 0x00060000},
    .DAT_004bf638 = {0x000b001e, 0x00050005, 0x00060000},
    .DAT_004bf648 = {0x000b0027, 0x00050005, 0x00060000},
    .DAT_004bf658 = {0x000b0030, 0x00050005, 0x00060000},
    .DAT_004bf668 = {0x000b0039, 0x00050005, 0x00060000},
    .DAT_004bf678 = {0x00270005, 0x00050005, 0x00080000},
    .DAT_004bf688 = {0x0027000e, 0x00050007, 0x00060000},
    .DAT_004bf698 = {0x00270017, 0x00050005, 0x00060000},
    .DAT_004bf6a8 = {0x00270020, 0x00050005, 0x00050000},
    .DAT_004bf6b8 = {0x00270029, 0x00050004, 0x00040000},
    .DAT_004bf6c8 = {0x001e000b, 0x00050003, 0x00080000},
    .DAT_004bf6d8 = {0xffffffff, 0x000fffff, 0x00040000},
    .DAT_004bf6e8 = {0x001e000a, 0x00050002, 0x00050000},
    .DAT_004bf6f8 = {0xffffffff, 0x000a0007, 0x00040000},
    .DAT_004bf708 = {0x0029001d, 0x00070003, 0x00070000},
    .DAT_004bf718 = {0x000b002e, 0x00070006, 0x00080000},
    .DAT_004bf728 = {0x00430009, 0x00070008, 0x00080000},
    .DAT_004bf738 = {0x00430001, 0x00070008, 0x00050000, 0x00000001, 0x00150022, 0x00060004},
    .DAT_004bf754 = {0x00010004, 0x004d000a, 0x00040006},
    .DAT_004bf764 = {0x00010004, 0x004d0013, 0x00040006},
    .DAT_004bf774 = {0x00010004, 0x004d001a, 0x00040007},
    .DAT_004bf784 = {0x00000004, 0x004d0002, 0x00040008},
    .DAT_004bf794 = {0x00000003, 0x004e0023, 0x00030005},
    .DAT_004bf7a4 = {
        0x0001fffc, 0x0056002a, 0x00040007, 0x00070000, 0x00000001, 0x00500033, 0x00090007,
        0x00090000, 0x00000002, 0x00430013, 0x00060009, 0x00090000, 0x00000002, 0x0043001d,
        0x00060009,
    },
};
_Static_assert(sizeof(struct swr_own_swrPlayerHUD_lightStreakParam) == 0x6268, "swr_own_swrPlayerHUD_lightStreakParam size");
_Static_assert(offsetof(struct swr_own_swrPlayerHUD_lightStreakParam, swrPlayerHUD_lightStreakParam) == 0x0, "swrPlayerHUD_lightStreakParam");
#pragma pop_macro("swrPlayerHUD_lightStreakParam")

// 0x0050cce4, 0x8 bytes
#pragma push_macro("swrPlayerHUD_frameBufferPrev2")
#undef swrPlayerHUD_frameBufferPrev2
struct __attribute__((packed)) swr_own_swrPlayerHUD_frameBufferPrev2 {
    int swrPlayerHUD_frameBufferPrev2;
    unsigned char DAT_0050cce8[0x4];
} SWR_BLOCK(swr_own_swrPlayerHUD_frameBufferPrev2) __attribute__((aligned(16)));
_Static_assert(sizeof(struct swr_own_swrPlayerHUD_frameBufferPrev2) == 0x8, "swr_own_swrPlayerHUD_frameBufferPrev2 size");
_Static_assert(offsetof(struct swr_own_swrPlayerHUD_frameBufferPrev2, swrPlayerHUD_frameBufferPrev2) == 0x0, "swrPlayerHUD_frameBufferPrev2");
#pragma pop_macro("swrPlayerHUD_frameBufferPrev2")

// 0x00e34a70, 0x10 bytes
#pragma push_macro("swrPlayerHUD_frameBuffers")
#undef swrPlayerHUD_frameBuffers
struct __attribute__((packed)) swr_own_swrPlayerHUD_frameBuffers {
    int swrPlayerHUD_frameBuffers[3];
    unsigned char DAT_00e34a7c[0x4];
} SWR_BLOCK(swr_own_swrPlayerHUD_frameBuffers) __attribute__((aligned(16)));
_Static_assert(sizeof(struct swr_own_swrPlayerHUD_frameBuffers) == 0x10, "swr_own_swrPlayerHUD_frameBuffers size");
_Static_assert(offsetof(struct swr_own_swrPlayerHUD_frameBuffers, swrPlayerHUD_frameBuffers) == 0x0, "swrPlayerHUD_frameBuffers");
#pragma pop_macro("swrPlayerHUD_frameBuffers")

// 0x00e997c0, 0xa0 bytes
#pragma push_macro("swrPlayerHUD_worldSpritePositions")
#undef swrPlayerHUD_worldSpritePositions
struct __attribute__((packed)) swr_own_swrPlayerHUD_worldSpritePositions {
    rdVector3 swrPlayerHUD_worldSpritePositions[13];
    unsigned char DAT_00e9985c[0x4];
} SWR_BLOCK(swr_own_swrPlayerHUD_worldSpritePositions) __attribute__((aligned(16)));
_Static_assert(sizeof(struct swr_own_swrPlayerHUD_worldSpritePositions) == 0xa0, "swr_own_swrPlayerHUD_worldSpritePositions size");
_Static_assert(offsetof(struct swr_own_swrPlayerHUD_worldSpritePositions, swrPlayerHUD_worldSpritePositions) == 0x0, "swrPlayerHUD_worldSpritePositions");
#pragma pop_macro("swrPlayerHUD_worldSpritePositions")

// 0x004b94b0
float SWR_DATA(swrPlayerHUD_zBufferDepthScale)[4] = {0.003921569f, 0.000015259022f, 5.960465e-08f, 2.3283064e-10f};

// 0x0050c088
int SWR_DATA(swrPlayerHUD_worldSpriteCount);

// 0x0050cce0
int SWR_DATA(swrPlayerHUD_frameBufferPrev);

// 0x0050cd0c
int SWR_DATA(swrPlayerHUD_frameCounter);

// 0x00e6b160
int SWR_DATA(swrPlayerHUD_frameBufferCurrent);

// 0x00e9a8a0
int SWR_DATA(swrPlayerHUD_worldSpritePixelX)[16];

// 0x00e9a8e0
float SWR_DATA(swrPlayerHUD_worldSpriteDepth)[16];

// 0x00e9a920
int SWR_DATA(swrPlayerHUD_worldSpritePixelY)[16];
