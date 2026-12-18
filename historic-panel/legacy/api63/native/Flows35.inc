int BeginPSQLoadSession(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=5 || f.size()!=1 || b.size()!=2) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[1]) return 0;
    switch(cursor) {
    case 0: break;
    case 6: goto resume6;
    case 13: goto resume13;
    case 24: goto resume24;
    case 30: goto resume30;
    default: return 0;
    }
    i[0] = IntOp(j.field("PSQLoadEpoch").GetSInt(),1,'+');
    j.field("PSQLoadEpoch").SetSInt(static_cast<int>(i[0]));
    j.field("TransformLoadInitializing").SetBool(static_cast<bool>(true));
    j.field("QueuedTransformEpoch").SetSInt(static_cast<int>(-1));
    i[1] = static_cast<int>(j.field("PSQLoadEpoch").GetSInt());
    return 6;
resume6:
    b[0] = i[1] == j.field("PSQLoadEpoch").GetSInt();
    b[0] = !b[0];
    if (!(b[0])) goto line11;
    return 0;
    goto line11;
line11:
    j.field("StrongCarryBusy").SetBool(static_cast<bool>(false));
    return 13;
resume13:
    j.field("ReviewStrongCarry").SetBool(static_cast<bool>(true));
    j.field("ReviewContinuousCarry").SetBool(static_cast<bool>(true));
    j.field("ReviewTransformCarry").SetBool(static_cast<bool>(true));
    i[0] = IntOp(j.field("AWUControlGeneration").GetSInt(),1,'+');
    j.field("AWUControlGeneration").SetSInt(static_cast<int>(i[0]));
    j.field("AWUControlChecks").SetSInt(static_cast<int>(0));
    j.field("BCNGBodyRequest").SetSInt(static_cast<int>(0));
    j.field("BCNGBodyRequestOwner").SetSInt(static_cast<int>(-1));
    j.field("BCNGBodyRequestLoad").SetSInt(static_cast<int>(-1));
    j.field("BCNGBodyAppliedLoad").SetSInt(static_cast<int>(-1));
    return 24;
resume24:
    j.field("BCNGBodyNeedsSync").SetBool(static_cast<bool>(true));
    j.field("BCNGLegacyMorphCleanupEpoch").SetSInt(static_cast<int>(-1));
    j.field("RemovedInflationCleanedLoadEpoch").SetSInt(static_cast<int>(-1));
    j.field("RemovedInflationNextSourceCheck").SetFloat(static_cast<float>(-1.0f));
    j.field("RemovedReproductionCleanedLoadEpoch").SetSInt(static_cast<int>(-1));
    return 30;
resume30:
    j.field("PSQReloadBusy").SetBool(static_cast<bool>(false));
    j.field("PSQReloadBusyEpoch").SetSInt(static_cast<int>(-1));
    j.field("PSQReloadCompletedEpoch").SetSInt(static_cast<int>(-1));
    j.field("RacialUISyncEpoch").SetSInt(static_cast<int>(-1));
    j.field("RacialUISyncBusy").SetBool(static_cast<bool>(false));
    j.field("ContinuousRecordSyncPending").SetBool(static_cast<bool>(true));
    j.field("TransformRecordSyncPending").SetBool(static_cast<bool>(true));
    j.field("SatiationRecordSyncPending").SetBool(static_cast<bool>(true));
    i[0] = IntOp(j.field("SatiationTimedRefreshEpoch").GetSInt(),1,'+');
    j.field("SatiationTimedRefreshEpoch").SetSInt(static_cast<int>(i[0]));
    j.field("SatiationTimedRefreshQueued").SetBool(static_cast<bool>(false));
    j.field("SatiationLastAttributeRefresh").SetFloat(static_cast<float>(-10.0f));
    return 0;
}

int PSQReload(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=4 || f.size()!=1 || b.size()!=2) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[1]) return 0;
    switch(cursor) {
    case 0: break;
    case 19: goto resume19;
    default: return 0;
    }
    i[0] = static_cast<int>(j.field("PSQLoadEpoch").GetSInt());
    b[0] = j.field("PSQReloadCompletedEpoch").GetSInt() == i[0];
    if (!(b[0])) goto line6;
    b[0] = !j.field("AlternateStartResumePending").GetBool();
line6:
    if (!(b[0])) goto line9;
    return 0;
    goto line9;
line9:
    b[0] = static_cast<bool>(j.field("PSQReloadBusy").GetBool());
    if (!(b[0])) goto line13;
    b[0] = j.field("PSQReloadBusyEpoch").GetSInt() == i[0];
line13:
    if (!(b[0])) goto line16;
    return 0;
    goto line16;
line16:
    j.field("PSQReloadBusy").SetBool(static_cast<bool>(true));
    j.field("PSQReloadBusyEpoch").SetSInt(static_cast<int>(i[0]));
    return 19;
resume19:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    if (!(b[0])) goto line24;
    b[0] = j.field("PSQReloadBusyEpoch").GetSInt() == i[0];
line24:
    if (!(b[0])) goto line28;
    j.field("PSQReloadBusy").SetBool(static_cast<bool>(false));
    j.field("TransformLoadInitializing").SetBool(static_cast<bool>(false));
    goto line28;
line28:
    return 0;
}

int PSQReloadCore(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=8 || f.size()!=5 || b.size()!=4) return 0;
    if (j.integer("PSQLoadEpoch")!=i[0]) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[5]) return 0;
    switch(cursor) {
    case 0: break;
    case 8: goto resume8;
    case 14: goto resume14;
    case 21: goto resume21;
    case 24: goto resume24;
    case 31: goto resume31;
    case 37: goto resume37;
    case 43: goto resume43;
    case 74: goto resume74;
    case 87: goto resume87;
    case 92: goto resume92;
    case 95: goto resume95;
    case 103: goto resume103;
    case 109: goto resume109;
    case 115: goto resume115;
    case 122: goto resume122;
    case 130: goto resume130;
    case 135: goto resume135;
    case 148: goto resume148;
    case 154: goto resume154;
    case 164: goto resume164;
    case 179: goto resume179;
    case 190: goto resume190;
    case 196: goto resume196;
    case 211: goto resume211;
    case 217: goto resume217;
    case 224: goto resume224;
    case 233: goto resume233;
    case 239: goto resume239;
    case 245: goto resume245;
    case 251: goto resume251;
    case 255: goto resume255;
    case 259: goto resume259;
    case 270: goto resume270;
    case 275: goto resume275;
    case 293: goto resume293;
    case 296: goto resume296;
    case 308: goto resume308;
    case 314: goto resume314;
    case 337: goto resume337;
    case 346: goto resume346;
    case 353: goto resume353;
    case 359: goto resume359;
    case 365: goto resume365;
    case 371: goto resume371;
    case 386: goto resume386;
    case 401: goto resume401;
    case 403: goto resume403;
    case 416: goto resume416;
    case 435: goto resume435;
    case 439: goto resume439;
    case 448: goto resume448;
    case 455: goto resume455;
    case 464: goto resume464;
    case 471: goto resume471;
    case 475: goto resume475;
    case 485: goto resume485;
    case 495: goto resume495;
    case 501: goto resume501;
    case 510: goto resume510;
    case 513: goto resume513;
    case 517: goto resume517;
    case 518: goto resume518;
    case 528: goto resume528;
    case 536: goto resume536;
    case 545: goto resume545;
    case 551: goto resume551;
    case 557: goto resume557;
    case 559: goto resume559;
    case 569: goto resume569;
    case 573: goto resume573;
    case 579: goto resume579;
    case 585: goto resume585;
    case 593: goto resume593;
    case 600: goto resume600;
    case 607: goto resume607;
    case 613: goto resume613;
    case 619: goto resume619;
    case 628: goto resume628;
    case 640: goto resume640;
    case 648: goto resume648;
    case 656: goto resume656;
    case 657: goto resume657;
    case 677: goto resume677;
    case 690: goto resume690;
    case 697: goto resume697;
    case 703: goto resume703;
    case 709: goto resume709;
    case 715: goto resume715;
    case 721: goto resume721;
    case 733: goto resume733;
    case 759: goto resume759;
    case 766: goto resume766;
    case 773: goto resume773;
    case 781: goto resume781;
    case 787: goto resume787;
    case 801: goto resume801;
    case 802: goto resume802;
    case 805: goto resume805;
    default: return 0;
    }
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line5;
    return 0;
    goto line5;
line5:
    j.field("EnergyModeAlt").SetBool(static_cast<bool>(false));
    j.field("MaxEnergyAtAltMode").SetFloat(static_cast<float>(0.0f));
    if(auto* old=j.prop<RE::SpellItem>("FortifyMSGBoxSpell")){
        auto* actor=j.prop<RE::Actor>("PlayerRef");
        if(actor && actor->HasSpell(old))actor->RemoveSpell(old);
    }
    if(j.flag("IsHenshined") && j.flag("HenshinHairColor") && !j.flag("IsHenshinchu") && !j.flag("AppearanceEditBusy") && !j.flag("AppearanceRecoveryPending")){
        // Run cache invalidation, race synchronization and guarded tint ahead of optional maintenance.
        b[3]=62;return 37;
    }
    return 8;
resume8:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line13;
    return 0;
    goto line13;
line13:
    return 14;
resume14:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line19;
    return 0;
    goto line19;
line19:
    return 21;
resume21:
    b[0] = !b[0];
    if (!(b[0])) goto line30;
    return 24;
resume24:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line29;
    return 0;
    goto line29;
line29:
    goto line30;
line30:
    return 31;
resume31:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line36;
    return 0;
    goto line36;
line36:
    if(b[3]==63){b[3]=0;goto line48;}
    if(b[3]==62){b[3]=0;return 103;}
    return 37;
resume37:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line42;
    return 0;
    goto line42;
line42:
    return 43;
resume43:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line48;
    return 0;
    goto line48;
line48:
    b[0] = static_cast<bool>(j.field("IsHenshined").GetBool());
    if (!(b[0])) goto line51;
    b[0] = static_cast<bool>(j.field("HenshinHairColor").GetBool());
line51:
    if (!(b[0])) goto line55;
    b[0] = !j.field("AppearanceRecoveryPending").GetBool();
line55:
    if (!(b[0])) goto line59;
    b[0] = !j.field("IsHenshinchu").GetBool();
line59:
    if (!(b[0])) goto line63;
    b[0] = !j.field("AppearanceEditBusy").GetBool();
line63:
    if (!(b[0])) goto line67;
    b[0] = !j.field("UninstallPrepared").GetBool();
line67:
    if (!(b[0])) goto line71;
    b[0] = !j.field("UninstallCleanupBusy").GetBool();
line71:
    if (!(b[0])) goto line102;
    i[1] = static_cast<int>(j.field("AppearanceOperationId").GetSInt());
    return 74;
resume74:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line79;
    return 0;
    goto line79;
line79:
    b[0] = i[1] == j.field("AppearanceOperationId").GetSInt();
    if (!(b[0])) goto line83;
    b[0] = static_cast<bool>(j.field("IsHenshined").GetBool());
line83:
    if (!(b[0])) goto line89;
    return 87;
resume87:
    b[0] = !b[0];
line89:
    if (!(b[0])) goto line93;
    return 92;
resume92:
    // Retry at the original stage if the player mesh was still attaching.
    if(b[3]==62 && !b[0])b[3]=63;
line93:
    if (!(b[0])) goto line96;
    return 95;
resume95:
    goto line96;
line96:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line101;
    return 0;
    goto line101;
line101:
    goto line102;
line102:
    if(b[3]==62 || b[3]==63)return 8;
    return 103;
resume103:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line108;
    return 0;
    goto line108;
line108:
    return 109;
resume109:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line114;
    return 0;
    goto line114;
line114:
    return 115;
resume115:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line120;
    return 0;
    goto line120;
line120:
    if (!(j.field("PSQJumpHeightOwned").GetBool())) goto line144;
    return 122;
resume122:
    f[0] = static_cast<float>(f[1]);
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line128;
    return 0;
    goto line128;
line128:
    f[1] = f[0] - j.field("PSQAppliedJumpHeight").GetFloat();
    return 130;
resume130:
    b[0] = f[1] >= 0.0010000000474974513f;
    if (!(b[0])) goto line143;
    j.field("PSQJumpHeightOwned").SetBool(static_cast<bool>(false));
    f[1] = f[0] - j.field("PSQSavedJumpHeight").GetFloat();
    return 135;
resume135:
    b[0] = f[1] >= 0.0010000000474974513f;
    j.field("PSQJumpHeightYielded").SetBool(static_cast<bool>(b[0]));
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line142;
    return 0;
    goto line142;
line142:
    goto line143;
line143:
    goto line144;
line144:
    i[2] = IntOp(j.field("ThrallSkillGrowthGeneration").GetSInt(),1,'+');
    j.field("ThrallSkillGrowthGeneration").SetSInt(static_cast<int>(i[2]));
    j.field("ThrallSkillGrowthBusy").SetBool(static_cast<bool>(false));
    return 148;
resume148:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line153;
    return 0;
    goto line153;
line153:
    return 154;
resume154:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line159;
    return 0;
    goto line159;
line159:
    i[2] = IntOp(j.field("RankAnimationRetryEpoch").GetSInt(),1,'+');
    j.field("RankAnimationRetryEpoch").SetSInt(static_cast<int>(i[2]));
    j.field("RankAnimationRetryBusy").SetBool(static_cast<bool>(false));
    j.field("RankAnimationPlaybackBusy").SetBool(static_cast<bool>(false));
    return 164;
resume164:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line169;
    return 0;
    goto line169;
line169:
    j.field("AlternateStartChecked").SetBool(static_cast<bool>(false));
    j.field("AlternateStartReleaseAfter").SetFloat(static_cast<float>(-1.0f));
    b[0] = !j.field("UninstallPrepared").GetBool();
    if (!(b[0])) goto line176;
    b[0] = !j.field("UninstallCleanupBusy").GetBool();
line176:
    if (!(b[0])) goto line180;
    return 179;
resume179:
line180:
    if (!(b[0])) goto line203;
    j.field("AlternateStartResumePending").SetBool(static_cast<bool>(true));
    f[1] = runtime34::Global(j,"GameDaysPassed");
    j.field("LastConsumeTime").SetFloat(static_cast<float>(f[1]));
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line189;
    return 0;
    goto line189;
line189:
    return 190;
resume190:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line195;
    return 0;
    goto line195;
line195:
    return 196;
resume196:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line201;
    return 0;
    goto line201;
line201:
    return 0;
    goto line203;
line203:
    b[0] = !j.field("UninstallPrepared").GetBool();
    if (!(b[0])) goto line208;
    b[0] = !j.field("UninstallCleanupBusy").GetBool();
line208:
    if (!(b[0])) goto line223;
    j.field("RacialTraitDrainBusy").SetBool(static_cast<bool>(false));
    return 211;
resume211:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line216;
    return 0;
    goto line216;
line216:
    return 217;
resume217:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line222;
    return 0;
    goto line222;
line222:
    goto line223;
line223:
    return 224;
resume224:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line229;
    return 0;
    goto line229;
line229:
    j.field("AppliedMovementValid").SetBool(static_cast<bool>(false));
    return 233;
resume233:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line238;
    return 0;
    goto line238;
line238:
    return 239;
resume239:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line244;
    return 0;
    goto line244;
line244:
    return 245;
resume245:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line250;
    return 0;
    goto line250;
line250:
    return 251;
resume251:
    j.field("EnergySenseLastToggleTime").SetFloat(static_cast<float>(-1.0f));
    j.field("EnergySenseRegistrationBusy").SetBool(static_cast<bool>(false));
    return 255;
resume255:
    b[0] = !b[0];
    if (!(b[0])) goto line265;
    return 259;
resume259:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line264;
    return 0;
    goto line264;
line264:
    goto line265;
line265:
    j.field("PSQOutfitModelsNormalized").SetBool(static_cast<bool>(false));
    j.field("ThrallConversionBusy").SetBool(static_cast<bool>(false));
    j.field("EnableCursePaintGradient").SetBool(static_cast<bool>(false));
    return 270;
resume270:
    b[0] = !b[0];
    if (!(b[0])) goto line277;
    return 275;
resume275:
    b[0] = !b[0];
line277:
    if (!(b[0])) goto line285;
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusCurseCloakSpell"));
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line284;
    return 0;
    goto line284;
line284:
    goto line285;
line285:
    b[0] = !j.field("UninstallPrepared").GetBool();
    if (!(b[0])) goto line290;
    b[0] = !j.field("UninstallCleanupBusy").GetBool();
line290:
    if (!(b[0])) goto line303;
    return 293;
resume293:
    b[0] = i[2] == 1;
    if (!(b[0])) goto line302;
    return 296;
resume296:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line301;
    return 0;
    goto line301;
line301:
    goto line302;
line302:
    goto line303;
line303:
    b[0] = static_cast<bool>(j.field("UninstallPrepared").GetBool());
    if (b[0]) goto line306;
    b[0] = static_cast<bool>(j.field("UninstallCleanupBusy").GetBool());
line306:
    if (!(b[0])) goto line321;
    return 308;
resume308:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line313;
    return 0;
    goto line313;
line313:
    return 314;
resume314:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line319;
    return 0;
    goto line319;
line319:
    return 0;
    goto line321;
line321:
    b[0] = static_cast<bool>(j.field("IsHenshined").GetBool());
    if (!(b[0])) goto line325;
    b[0] = !j.field("AppearanceRecoveryPending").GetBool();
line325:
    if (!(b[0])) goto line329;
    b[0] = !j.field("IsHenshinchu").GetBool();
line329:
    if (!(b[0])) goto line333;
    b[0] = !j.field("AppearanceEditBusy").GetBool();
line333:
    b[1] = static_cast<bool>(b[0]);
    i[3] = static_cast<int>(j.field("AppearanceOperationId").GetSInt());
    if (!(b[1])) goto line343;
    return 337;
resume337:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line342;
    return 0;
    goto line342;
line342:
    goto line343;
line343:
    b[0] = j.field("SuccubusOutfitSelection").GetSInt() == 0;
    if (!(b[0])) goto line352;
    return 346;
resume346:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line351;
    return 0;
    goto line351;
line351:
    goto line352;
line352:
    return 353;
resume353:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line358;
    return 0;
    goto line358;
line358:
    return 359;
resume359:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line364;
    return 0;
    goto line364;
line364:
    return 365;
resume365:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line370;
    return 0;
    goto line370;
line370:
    return 371;
resume371:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line376;
    return 0;
    goto line376;
line376:
    b[0] = static_cast<bool>(j.field("IsHenshined").GetBool());
    if (!(b[0])) goto line380;
    b[0] = !j.field("AppearanceRecoveryPending").GetBool();
line380:
    if (!(b[0])) goto line384;
    b[0] = !j.field("HenshinEyes").GetBool();
line384:
    if (!(b[0])) goto line392;
    return 386;
resume386:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line391;
    return 0;
    goto line391;
line391:
    goto line392;
line392:
    b[0] = j.field("SuccubusHairSelection").GetSInt() < 0;
    if (b[0]) goto line397;
    b[0] = j.field("SuccubusHairSelection").GetSInt() > 4;
line397:
    if (!(b[0])) goto line400;
    j.field("SuccubusHairSelection").SetSInt(static_cast<int>(0));
    goto line400;
line400:
    return 401;
resume401:
    return 403;
resume403:
    b[0] = !b[0];
    j.field("HenshinHair").SetBool(static_cast<bool>(b[0]));
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line410;
    return 0;
    goto line410;
line410:
    b[0] = static_cast<bool>(j.field("IsHenshined").GetBool());
    if (!(b[0])) goto line414;
    b[0] = !j.field("AppearanceRecoveryPending").GetBool();
line414:
    if (!(b[0])) goto line422;
    return 416;
resume416:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line421;
    return 0;
    goto line421;
line421:
    goto line445;
line422:
    b[0] = !j.field("IsHenshined").GetBool();
    if (!(b[0])) goto line427;
    b[0] = !j.field("AppearanceEditBusy").GetBool();
line427:
    if (!(b[0])) goto line431;
    b[0] = !j.field("AppearanceRecoveryPending").GetBool();
line431:
    if (!(b[0])) goto line437;
    return 435;
resume435:
    b[0] = !b[0];
line437:
    if (!(b[0])) goto line445;
    return 439;
resume439:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line444;
    return 0;
    goto line444;
line444:
    goto line445;
line445:
    i[2] = IntOp(j.field("ActiveDigestionGeneration").GetSInt(),1,'+');
    j.field("ActiveDigestionGeneration").SetSInt(static_cast<int>(i[2]));
    return 448;
resume448:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line453;
    return 0;
    goto line453;
line453:
    return 455;
resume455:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line460;
    return 0;
    goto line460;
line460:
    j.field("ManagedAbilitiesBusy").SetBool(static_cast<bool>(false));
    b[0] = !j.field("ManagedAbilitiesInitialized").GetBool();
    if (!(b[0])) goto line470;
    return 464;
resume464:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line469;
    return 0;
    goto line469;
line469:
    goto line470;
line470:
    return 471;
resume471:
    b[0] = i[2] >= 0;
    if (b[0]) goto line477;
    return 475;
resume475:
    b[0] = i[2] >= 0;
line477:
    b[2] = static_cast<bool>(b[0]);
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line483;
    return 0;
    goto line483;
line483:
    if (!(j.field("EFFActive").GetBool())) goto line491;
    return 485;
resume485:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line490;
    return 0;
    goto line490;
line490:
    goto line495;
line491:
    return 495;
resume495:
line495:
    j.field("AppliedBellyScale").SetFloat(static_cast<float>(-1.0f));
    j.field("ManualDigestionBusy").SetBool(static_cast<bool>(false));
    j.field("RankMagicCostBusy").SetBool(static_cast<bool>(false));
    j.field("AppliedRankMagicCostTier").SetSInt(static_cast<int>(-1));
    if (!(j.field("AproposRepairBusy").GetBool())) goto line507;
    return 501;
resume501:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line506;
    return 0;
    goto line506;
line506:
    goto line507;
line507:
    i[2] = IntOp(j.field("AproposRepairTicket").GetSInt(),1,'+');
    j.field("AproposRepairTicket").SetSInt(static_cast<int>(i[2]));
    return 510;
resume510:
    if (!(b[0])) goto line515;
    return 513;
resume513:
    b[0] = !b[0];
line515:
    if (!(b[0])) goto line524;
    return 517;
resume517:
    return 518;
resume518:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line523;
    return 0;
    goto line523;
line523:
    goto line524;
line524:
    j.field("AttributeDrainBusy").SetBool(static_cast<bool>(false));
    j.field("AppliedBreastScale").SetFloat(static_cast<float>(-1.0f));
    j.field("AppliedEnergyDisplayPercent").SetFloat(static_cast<float>(-1.0f));
    return 528;
resume528:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line533;
    return 0;
    goto line533;
line533:
    j.field("BodySelectionRefreshBusy").SetBool(static_cast<bool>(false));
    j.field("SatiationLastAttributeRefresh").SetFloat(static_cast<float>(-10.0f));
    return 536;
resume536:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line541;
    return 0;
    goto line541;
line541:
    i[2] = static_cast<int>(runtime34::Global(j,"PlayerIsSuccubus"));
    b[0] = i[2] == 1;
    if (!(b[0])) goto line687;
    return 545;
resume545:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line550;
    return 0;
    goto line550;
line550:
    return 551;
resume551:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line556;
    return 0;
    goto line556;
line556:
    return 557;
resume557:
    if (!(b[0])) goto line565;
    return 559;
resume559:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line564;
    return 0;
    goto line564;
line564:
    goto line565;
line565:
    f[1] = runtime34::Global(j,"SuccubusRank");
    f[1] = 3.0f * f[1];
    f[2] = runtime34::Global(j,"SuccubusEXP");
    return 569;
resume569:
    f[2] = f[1] + f[2];
    f[2] = f[2] / 100.0f;
    f[2] = f[2] + 1.0f;
    return 573;
resume573:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line578;
    return 0;
    goto line578;
line578:
    return 579;
resume579:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line584;
    return 0;
    goto line584;
line584:
    return 585;
resume585:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line590;
    return 0;
    goto line590;
line590:
    if (!(b[2])) goto line599;
    return 593;
resume593:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line598;
    return 0;
    goto line598;
line598:
    goto line599;
line599:
    return 600;
resume600:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line605;
    return 0;
    goto line605;
line605:
    if (!(j.field("SuccubusNightEyeEnabled").GetBool())) goto line625;
    return 607;
resume607:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line612;
    return 0;
    goto line612;
line612:
    return 613;
resume613:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line618;
    return 0;
    goto line618;
line618:
    return 619;
resume619:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line624;
    return 0;
    goto line624;
line624:
    goto line625;
line625:
    return 628;
resume628:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line633;
    return 0;
    goto line633;
line633:
    b[0] = static_cast<bool>(j.field("IsHenshined").GetBool());
    if (!(b[0])) goto line637;
    b[0] = !j.field("AppearanceRecoveryPending").GetBool();
line637:
    if (!(b[0])) goto line686;
    if (!(j.field("HenshinBody").GetBool())) goto line646;
    return 640;
resume640:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line645;
    return 0;
    goto line645;
line645:
    goto line646;
line646:
    if (!(j.field("HenshinSkin").GetBool())) goto line654;
    return 648;
resume648:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line653;
    return 0;
    goto line653;
line653:
    goto line654;
line654:
    f[2] = runtime34::Global(j,"SuccubusEXP");
    return 656;
resume656:
    return 657;
resume657:
    f[2] = f[2] / 2.0f;
    f[3] = static_cast<float>(f[2]);
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line664;
    return 0;
    goto line664;
line664:
    b[0] = f[3] < 1.0f;
    if (!(b[0])) goto line668;
    f[3] = static_cast<float>(1.0f);
    goto line668;
line668:
    i[4] = static_cast<int>(0);
line669:
    b[0] = i[4] <= 6;
    if (!(b[0])) goto line685;
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line676;
    return 0;
    goto line676;
line676:
    return 677;
resume677:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line682;
    return 0;
    goto line682;
line682:
    i[2] = IntOp(i[4],1,'+');
    i[4] = static_cast<int>(i[2]);
    goto line669;
line685:
    goto line686;
line686:
    goto line687;
line687:
    b[0] = !j.field("IsHenshined").GetBool();
    if (!(b[0])) goto line696;
    return 690;
resume690:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line695;
    return 0;
    goto line695;
line695:
    goto line696;
line696:
    return 697;
resume697:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line702;
    return 0;
    goto line702;
line702:
    return 703;
resume703:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line708;
    return 0;
    goto line708;
line708:
    return 709;
resume709:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line714;
    return 0;
    goto line714;
line714:
    return 715;
resume715:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line720;
    return 0;
    goto line720;
line720:
    return 721;
resume721:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line726;
    return 0;
    goto line726;
line726:
    b[0] = static_cast<bool>(j.field("IsHenshined").GetBool());
    if (!(b[0])) goto line730;
    b[0] = !j.field("AppearanceRecoveryPending").GetBool();
line730:
    if (!(b[0])) goto line772;
    if (!(j.field("HenshinBody").GetBool())) goto line739;
    return 733;
resume733:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line738;
    return 0;
    goto line738;
line738:
    goto line739;
line739:
    b[0] = static_cast<bool>(j.field("HenshinSkin").GetBool());
    if (b[0]) goto line742;
    b[0] = static_cast<bool>(j.field("HenshinHairColor").GetBool());
line742:
    if (b[0]) goto line757;
    b[0] = static_cast<bool>(b[1]);
    if (!(b[0])) goto line748;
    b[0] = i[3] == j.field("AppearanceOperationId").GetSInt();
line748:
    if (!(b[0])) goto line752;
    b[0] = !j.field("AppearanceEditBusy").GetBool();
line752:
    if (!(b[0])) goto line756;
    b[0] = !j.field("IsHenshinchu").GetBool();
line756:
line757:
    if (!(b[0])) goto line765;
    return 759;
resume759:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line764;
    return 0;
    goto line764;
line764:
    goto line765;
line765:
    return 766;
resume766:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line771;
    return 0;
    goto line771;
line771:
    goto line772;
line772:
    return 773;
resume773:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line778;
    return 0;
    goto line778;
line778:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    if (!(b[0])) goto line813;
    return 781;
resume781:
    if (!(b[0])) goto line806;
    i[2] = static_cast<int>(runtime34::Global(j,"PlayerIsSuccubus"));
    b[0] = i[2] == 1;
    if (!(b[0])) goto line790;
    return 787;
resume787:
    b[0] = i[2] == 0;
    b[0] = !b[0];
line790:
    if (!(b[0])) goto line794;
    b[0] = !j.field("UninstallPrepared").GetBool();
line794:
    if (!(b[0])) goto line798;
    b[0] = !j.field("UninstallCleanupBusy").GetBool();
line798:
    if (!(b[0])) goto line804;
    return 801;
resume801:
    return 802;
resume802:
    f[4] = static_cast<float>(f[2]);
    goto line805;
line804:
    return 805;
resume805:
line805:
    goto line806;
line806:
    b[0] = j.integer("PSQLoadEpoch")==i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line811;
    return 0;
    goto line811;
line811:
    j.field("PSQReloadCompletedEpoch").SetSInt(static_cast<int>(i[0]));
    goto line813;
line813:
    return 0;
}

int QuitSuccubus(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=5 || f.size()!=4 || b.size()!=5) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[2]) return 0;
    switch(cursor) {
    case 0: break;
    case 1: goto resume1;
    case 3: goto resume3;
    case 7: goto resume7;
    case 10: goto resume10;
    case 19: goto resume19;
    case 38: goto resume38;
    case 48: goto resume48;
    case 50: goto resume50;
    case 63: goto resume63;
    case 70: goto resume70;
    case 77: goto resume77;
    case 114: goto resume114;
    case 115: goto resume115;
    case 121: goto resume121;
    case 151: goto resume151;
    case 157: goto resume157;
    case 175: goto resume175;
    case 181: goto resume181;
    case 187: goto resume187;
    case 199: goto resume199;
    case 205: goto resume205;
    case 211: goto resume211;
    case 217: goto resume217;
    case 223: goto resume223;
    case 229: goto resume229;
    case 238: goto resume238;
    case 239: goto resume239;
    case 240: goto resume240;
    case 242: goto resume242;
    case 245: goto resume245;
    case 252: goto resume252;
    case 258: goto resume258;
    case 264: goto resume264;
    case 271: goto resume271;
    case 277: goto resume277;
    case 283: goto resume283;
    case 291: goto resume291;
    case 300: goto resume300;
    case 306: goto resume306;
    case 319: goto resume319;
    case 326: goto resume326;
    case 330: goto resume330;
    case 340: goto resume340;
    case 347: goto resume347;
    case 353: goto resume353;
    case 354: goto resume354;
    case 360: goto resume360;
    case 372: goto resume372;
    case 380: goto resume380;
    case 387: goto resume387;
    case 393: goto resume393;
    case 399: goto resume399;
    case 406: goto resume406;
    case 413: goto resume413;
    case 420: goto resume420;
    case 427: goto resume427;
    case 434: goto resume434;
    case 441: goto resume441;
    case 448: goto resume448;
    case 455: goto resume455;
    case 466: goto resume466;
    case 472: goto resume472;
    case 478: goto resume478;
    case 484: goto resume484;
    case 491: goto resume491;
    case 557: goto resume557;
    case 563: goto resume563;
    case 569: goto resume569;
    case 576: goto resume576;
    case 816: goto resume816;
    case 822: goto resume822;
    case 823: goto resume823;
    case 829: goto resume829;
    case 830: goto resume830;
    case 1010: goto resume1010;
    case 1012: goto resume1012;
    case 1019: goto resume1019;
    case 1182: goto resume1182;
    case 1188: goto resume1188;
    case 1201: goto resume1201;
    case 1207: goto resume1207;
    default: return 0;
    }
    return 1;
resume1:
    if (!(b[0])) goto line5;
    return 3;
resume3:
    return 0;
    goto line5;
line5:
    return 7;
resume7:
    if (b[0]) goto line11;
    return 10;
resume10:
line11:
    if (!(b[0])) goto line14;
    return 0;
    goto line14;
line14:
    b[0] = !j.field("UninstallCleanupBusy").GetBool();
    b[1] = static_cast<bool>(b[0]);
    b[0] = static_cast<bool>(b[1]);
    if (!(b[0])) goto line21;
    return 19;
resume19:
    b[0] = !b[0];
line21:
    if (!(b[0])) goto line24;
    return 0;
    goto line24;
line24:
    i[0] = static_cast<int>(j.field("AppearanceOperationId").GetSInt());
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line30;
    return 0;
    goto line30;
line30:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line35;
    return 0;
    goto line35;
line35:
    b[0] = static_cast<bool>(b[1]);
    if (!(b[0])) goto line40;
    return 38;
resume38:
    b[0] = !b[0];
line40:
    if (!(b[0])) goto line52;
    if (!(b[1])) goto line49;
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line47;
    return 0;
    goto line47;
line47:
    return 48;
resume48:
    goto line49;
line49:
    return 50;
resume50:
    return 0;
    goto line52;
line52:
    b[0] = i[0] == j.field("AppearanceOperationId").GetSInt();
    b[0] = !b[0];
    if (!(b[0])) goto line57;
    return 0;
    goto line57;
line57:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line62;
    return 0;
    goto line62;
line62:
    return 63;
resume63:
    f[0] = static_cast<float>(f[1]);
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line69;
    return 0;
    goto line69;
line69:
    return 70;
resume70:
    f[2] = static_cast<float>(f[1]);
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line76;
    return 0;
    goto line76;
line76:
    return 77;
resume77:
    f[3] = static_cast<float>(f[1]);
    b[0] = static_cast<bool>(b[1]);
    if (b[0]) goto line82;
    b[0] = !j.field("RetirementPoolsPending").GetBool();
line82:
    if (!(b[0])) goto line108;
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line88;
    return 0;
    goto line88;
line88:
    j.field("RetirementSavedHealth").SetFloat(static_cast<float>(f[0]));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line94;
    return 0;
    goto line94;
line94:
    j.field("RetirementSavedMagicka").SetFloat(static_cast<float>(f[2]));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line100;
    return 0;
    goto line100;
line100:
    j.field("RetirementSavedStamina").SetFloat(static_cast<float>(f[3]));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line106;
    return 0;
    goto line106;
line106:
    j.field("RetirementPoolsPending").SetBool(static_cast<bool>(true));
    goto line108;
line108:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line113;
    return 0;
    goto line113;
line113:
    return 114;
resume114:
    return 115;
resume115:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line120;
    return 0;
    goto line120;
line120:
    return 121;
resume121:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line126;
    return 0;
    goto line126;
line126:
    j.field("TransformClockReady").SetBool(static_cast<bool>(false));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line132;
    return 0;
    goto line132;
line132:
    j.field("PendingRankAnimation").SetSInt(static_cast<int>(0));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line138;
    return 0;
    goto line138;
line138:
    j.field("LastRankAnimation").SetSInt(static_cast<int>(0));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line144;
    return 0;
    goto line144;
line144:
    j.field("RankAnimationReadyAt").SetFloat(static_cast<float>(0.0f));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line150;
    return 0;
    goto line150;
line150:
    return 151;
resume151:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line156;
    return 0;
    goto line156;
line156:
    return 157;
resume157:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line162;
    return 0;
    goto line162;
line162:
    j.field("StableAppliedContinuousMode").SetSInt(static_cast<int>(-1));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line168;
    return 0;
    goto line168;
line168:
    j.field("AlternateStartBecomePending").SetBool(static_cast<bool>(false));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line174;
    return 0;
    goto line174;
line174:
    return 175;
resume175:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line180;
    return 0;
    goto line180;
line180:
    return 181;
resume181:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line186;
    return 0;
    goto line186;
line186:
    return 187;
resume187:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line192;
    return 0;
    goto line192;
line192:
    j.field("AppliedBreastScale").SetFloat(static_cast<float>(-1.0f));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line198;
    return 0;
    goto line198;
line198:
    return 199;
resume199:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line204;
    return 0;
    goto line204;
line204:
    return 205;
resume205:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line210;
    return 0;
    goto line210;
line210:
    return 211;
resume211:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line216;
    return 0;
    goto line216;
line216:
    return 217;
resume217:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line222;
    return 0;
    goto line222;
line222:
    return 223;
resume223:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line228;
    return 0;
    goto line228;
line228:
    return 229;
resume229:
    f[1] = runtime34::Global(j,"PlayerIsSuccubus");
    b[0] = f[1] == 1.0f;
    if (!(b[0])) goto line1189;
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line237;
    return 0;
    goto line237;
line237:
    return 238;
resume238:
    return 239;
resume239:
    return 240;
resume240:
    return 242;
resume242:
    b[0] = !b[0];
    if (!(b[0])) goto line246;
    return 245;
resume245:
    goto line246;
line246:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line251;
    return 0;
    goto line251;
line251:
    return 252;
resume252:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line257;
    return 0;
    goto line257;
line257:
    return 258;
resume258:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line263;
    return 0;
    goto line263;
line263:
    return 264;
resume264:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line269;
    return 0;
    goto line269;
line269:
    return 271;
resume271:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line276;
    return 0;
    goto line276;
line276:
    return 277;
resume277:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line282;
    return 0;
    goto line282;
line282:
    return 283;
resume283:
    b[0] = !j.field("UninstallCleanupBusy").GetBool();
    if (!(b[0])) goto line292;
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line290;
    return 0;
    goto line290;
line290:
    return 291;
resume291:
    goto line292;
line292:
    if (!(j.field("IsHenshined").GetBool())) goto line449;
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line298;
    return 0;
    goto line298;
line298:
    return 300;
resume300:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line305;
    return 0;
    goto line305;
line305:
    return 306;
resume306:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line311;
    return 0;
    goto line311;
line311:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusWaterWalking"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line317;
    return 0;
    goto line317;
line317:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusArmorSpell"));
    return 319;
resume319:
    b[2] = static_cast<bool>(j.field("HenshinBody").GetBool());
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line325;
    return 0;
    goto line325;
line325:
    return 326;
resume326:
    if (b[0]) goto line332;
    return 330;
resume330:
    b[0] = !b[0];
line332:
    b[3] = static_cast<bool>(b[0]);
    if (!(j.field("HenshinBody").GetBool())) goto line341;
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line339;
    return 0;
    goto line339;
line339:
    return 340;
resume340:
    goto line341;
line341:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line346;
    return 0;
    goto line346;
line346:
    return 347;
resume347:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line352;
    return 0;
    goto line352;
line352:
    return 353;
resume353:
    return 354;
resume354:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line359;
    return 0;
    goto line359;
line359:
    return 360;
resume360:
    b[0] = i[0] == j.field("AppearanceOperationId").GetSInt();
    b[0] = !b[0];
    if (!(b[0])) goto line365;
    return 0;
    goto line365;
line365:
    if (!(b[2])) goto line373;
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line371;
    return 0;
    goto line371;
line371:
    return 372;
resume372:
    goto line373;
line373:
    if (!(b[3])) goto line381;
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line379;
    return 0;
    goto line379;
line379:
    return 380;
resume380:
    goto line381;
line381:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line386;
    return 0;
    goto line386;
line386:
    return 387;
resume387:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line392;
    return 0;
    goto line392;
line392:
    return 393;
resume393:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line398;
    return 0;
    goto line398;
line398:
    return 399;
resume399:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line404;
    return 0;
    goto line404;
line404:
    j.field("IsHenshined").SetBool(static_cast<bool>(false));
    return 406;
resume406:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line411;
    return 0;
    goto line411;
line411:
    return 413;
resume413:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line418;
    return 0;
    goto line418;
line418:
    return 420;
resume420:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line425;
    return 0;
    goto line425;
line425:
    return 427;
resume427:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line432;
    return 0;
    goto line432;
line432:
    return 434;
resume434:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line439;
    return 0;
    goto line439;
line439:
    return 441;
resume441:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line446;
    return 0;
    goto line446;
line446:
    return 448;
resume448:
    goto line449;
line449:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line454;
    return 0;
    goto line454;
line454:
    return 455;
resume455:
    b[0] = i[0] == j.field("AppearanceOperationId").GetSInt();
    b[0] = !b[0];
    if (!(b[0])) goto line460;
    return 0;
    goto line460;
line460:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line465;
    return 0;
    goto line465;
line465:
    return 466;
resume466:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line471;
    return 0;
    goto line471;
line471:
    return 472;
resume472:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line477;
    return 0;
    goto line477;
line477:
    return 478;
resume478:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line483;
    return 0;
    goto line483;
line483:
    return 484;
resume484:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line489;
    return 0;
    goto line489;
line489:
    return 491;
resume491:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line496;
    return 0;
    goto line496;
line496:
    b[0] = Remove(j,j.prop<RE::SpellItem>("HenshinSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line502;
    return 0;
    goto line502;
line502:
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyMagickaSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line508;
    return 0;
    goto line508;
line508:
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyCarrySpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line514;
    return 0;
    goto line514;
line514:
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyHealthSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line520;
    return 0;
    goto line520;
line520:
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyStaminaSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line526;
    return 0;
    goto line526;
line526:
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyUnarmedSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line532;
    return 0;
    goto line532;
line532:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusStorageSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line538;
    return 0;
    goto line538;
line538:
    b[0] = Remove(j,j.prop<RE::SpellItem>("ImmunityToSTD"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line544;
    return 0;
    goto line544;
line544:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusSatiatySpellA"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line550;
    return 0;
    goto line550;
line550:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusSatiatySpellB"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line556;
    return 0;
    goto line556;
line556:
    return 557;
resume557:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line562;
    return 0;
    goto line562;
line562:
    return 563;
resume563:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line568;
    return 0;
    goto line568;
line568:
    return 569;
resume569:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line574;
    return 0;
    goto line574;
line574:
    return 576;
resume576:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line581;
    return 0;
    goto line581;
line581:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusStarvation"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line587;
    return 0;
    goto line587;
line587:
    b[0] = Remove(j,j.prop<RE::SpellItem>("StarkRealitySpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line593;
    return 0;
    goto line593;
line593:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusSpellLearningMSGBoxSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line599;
    return 0;
    goto line599;
line599:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuKanashibari"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line605;
    return 0;
    goto line605;
line605:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainStaminaSpell01"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line611;
    return 0;
    goto line611;
line611:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainStaminaSpell02"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line617;
    return 0;
    goto line617;
line617:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainStaminaSpell03"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line623;
    return 0;
    goto line623;
line623:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainStaminaSpell04"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line629;
    return 0;
    goto line629;
line629:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainStaminaSpell05"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line635;
    return 0;
    goto line635;
line635:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainStaminaSpell06"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line641;
    return 0;
    goto line641;
line641:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainStaminaSpell07"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line647;
    return 0;
    goto line647;
line647:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainStaminaSpell08"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line653;
    return 0;
    goto line653;
line653:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainHealthSpell01"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line659;
    return 0;
    goto line659;
line659:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainHealthSpell02"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line665;
    return 0;
    goto line665;
line665:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainHealthSpell03"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line671;
    return 0;
    goto line671;
line671:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainHealthSpell04"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line677;
    return 0;
    goto line677;
line677:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainHealthSpell05"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line683;
    return 0;
    goto line683;
line683:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainHealthSpell06"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line689;
    return 0;
    goto line689;
line689:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainHealthSpell07"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line695;
    return 0;
    goto line695;
line695:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainHealthSpell08"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line701;
    return 0;
    goto line701;
line701:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainFF01"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line707;
    return 0;
    goto line707;
line707:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainFF02"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line713;
    return 0;
    goto line713;
line713:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainFF03"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line719;
    return 0;
    goto line719;
line719:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainFF04"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line725;
    return 0;
    goto line725;
line725:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainFF05"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line731;
    return 0;
    goto line731;
line731:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainFF06"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line737;
    return 0;
    goto line737;
line737:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainFF07"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line743;
    return 0;
    goto line743;
line743:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainFF08"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line749;
    return 0;
    goto line749;
line749:
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyMSGBoxSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line755;
    return 0;
    goto line755;
line755:
    b[0] = Remove(j,j.prop<RE::SpellItem>("StatsMSGBoxSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line761;
    return 0;
    goto line761;
line761:
    utilityPowers::Set(RE::PlayerCharacter::GetSingleton(),false);
    b[0] = Remove(j,j.prop<RE::SpellItem>("RestoreMagickaSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line767;
    return 0;
    goto line767;
line767:
    b[0] = Remove(j,j.prop<RE::SpellItem>("CreatePenisSpellSelf"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line773;
    return 0;
    goto line773;
line773:
    b[0] = Remove(j,j.prop<RE::SpellItem>("CreatePenisSpellOther"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line779;
    return 0;
    goto line779;
line779:
    b[0] = Remove(j,j.prop<RE::SpellItem>("PSQSoulGemImpregnateSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line785;
    return 0;
    goto line785;
line785:
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifySneakSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line791;
    return 0;
    goto line791;
line791:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusCurseSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line797;
    return 0;
    goto line797;
line797:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusSummonMerchantSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line803;
    return 0;
    goto line803;
line803:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusRaiseArousalSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line809;
    return 0;
    goto line809;
line809:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusArousalCloakSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line815;
    return 0;
    goto line815;
line815:
    return 816;
resume816:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line821;
    return 0;
    goto line821;
line821:
    return 822;
resume822:
    return 823;
resume823:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line828;
    return 0;
    goto line828;
line828:
    return 829;
resume829:
    return 830;
resume830:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line835;
    return 0;
    goto line835;
line835:
    b[0] = Remove(j,j.prop<RE::SpellItem>("DetectArousalCloakSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line841;
    return 0;
    goto line841;
line841:
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyBartarSpell1"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line847;
    return 0;
    goto line847;
line847:
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyBartarSpell2"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line853;
    return 0;
    goto line853;
line853:
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyBartarSpell3"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line859;
    return 0;
    goto line859;
line859:
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyBartarSpell4"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line865;
    return 0;
    goto line865;
line865:
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyBartarSpell5"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line871;
    return 0;
    goto line871;
line871:
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyBartarSpell6"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line877;
    return 0;
    goto line877;
line877:
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyBartarSpell7"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line883;
    return 0;
    goto line883;
line883:
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyBartarSpell8"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line889;
    return 0;
    goto line889;
line889:
    b[0] = Remove(j,j.prop<RE::SpellItem>("MasturbationSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line895;
    return 0;
    goto line895;
line895:
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyDestructionSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line901;
    return 0;
    goto line901;
line901:
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyIllusionSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line907;
    return 0;
    goto line907;
line907:
    Remove(j,j.prop<RE::BGSPerk>("SuccubusFeed"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line913;
    return 0;
    goto line913;
line913:
    Remove(j,j.prop<RE::BGSPerk>("FortifyIllusionPerk"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line919;
    return 0;
    goto line919;
line919:
    Remove(j,j.prop<RE::BGSPerk>("FortifySneakPerk"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line925;
    return 0;
    goto line925;
line925:
    Remove(j,j.prop<RE::BGSPerk>("FortifyBartarPerk"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line931;
    return 0;
    goto line931;
line931:
    Remove(j,j.prop<RE::BGSPerk>("SuccubusWingPerk"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line937;
    return 0;
    goto line937;
line937:
    Remove(j,j.prop<RE::BGSPerk>("SuccubusSpellBoostPerk"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line943;
    return 0;
    goto line943;
line943:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuFirebolt"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line949;
    return 0;
    goto line949;
line949:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuIceSpike"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line955;
    return 0;
    goto line955;
line955:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuLightningBolt"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line961;
    return 0;
    goto line961;
line961:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuFireball"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line967;
    return 0;
    goto line967;
line967:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuIceStorm"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line973;
    return 0;
    goto line973;
line973:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuChainLightning"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line979;
    return 0;
    goto line979;
line979:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuIncinerate"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line985;
    return 0;
    goto line985;
line985:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuIcySpear"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line991;
    return 0;
    goto line991;
line991:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuThunderbolt"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line997;
    return 0;
    goto line997;
line997:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuFireStorm"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1003;
    return 0;
    goto line1003;
line1003:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuBlizzard"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1009;
    return 0;
    goto line1009;
line1009:
    return 1010;
resume1010:
    return 1012;
resume1012:
    if (!(b[0])) goto line1025;
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1018;
    return 0;
    goto line1018;
line1018:
    return 1019;
resume1019:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1024;
    return 0;
    goto line1024;
line1024:
    goto line1025;
line1025:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuCourage"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1031;
    return 0;
    goto line1031;
line1031:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuCalm"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1037;
    return 0;
    goto line1037;
line1037:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuFear"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1043;
    return 0;
    goto line1043;
line1043:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuFury"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1049;
    return 0;
    goto line1049;
line1049:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuRally"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1055;
    return 0;
    goto line1055;
line1055:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuPacify"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1061;
    return 0;
    goto line1061;
line1061:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuRout"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1067;
    return 0;
    goto line1067;
line1067:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuFrenzy"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1073;
    return 0;
    goto line1073;
line1073:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuCallToArms"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1079;
    return 0;
    goto line1079;
line1079:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuHarmony"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1085;
    return 0;
    goto line1085;
line1085:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuHysteria"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1091;
    return 0;
    goto line1091;
line1091:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuMayhem"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1097;
    return 0;
    goto line1097;
line1097:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuOakflesh"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1103;
    return 0;
    goto line1103;
line1103:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuIronflesh"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1109;
    return 0;
    goto line1109;
line1109:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuStoneflesh"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1115;
    return 0;
    goto line1115;
line1115:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuEbonyflesh"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1121;
    return 0;
    goto line1121;
line1121:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuDragonhide"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1127;
    return 0;
    goto line1127;
line1127:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuHealOther"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1133;
    return 0;
    goto line1133;
line1133:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuFastHealing"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1139;
    return 0;
    goto line1139;
line1139:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuGrandHealing"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1145;
    return 0;
    goto line1145;
line1145:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuCloseWounds"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1151;
    return 0;
    goto line1151;
line1151:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccuParalyze"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1157;
    return 0;
    goto line1157;
line1157:
    b[0] = Remove(j,j.prop<RE::SpellItem>("PSQSoulGemBirthingSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1163;
    return 0;
    goto line1163;
line1163:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusCharmSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1169;
    return 0;
    goto line1169;
line1169:
    b[0] = Remove(j,j.prop<RE::SpellItem>("CumInflationSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1175;
    return 0;
    goto line1175;
line1175:
    b[0] = Remove(j,j.prop<RE::SpellItem>("MagicResistanceSpell"));
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1181;
    return 0;
    goto line1181;
line1181:
    return 1182;
resume1182:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1187;
    return 0;
    goto line1187;
line1187:
    return 1188;
resume1188:
    goto line1189;
line1189:
    b[0] = i[0] == j.field("AppearanceOperationId").GetSInt();
    b[0] = !b[0];
    if (!(b[0])) goto line1194;
    return 0;
    goto line1194;
line1194:
    if (!(b[1])) goto line1208;
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1200;
    return 0;
    goto line1200;
line1200:
    return 1201;
resume1201:
    b[0] = runtime34::OwnerCurrent(j,i[0],b[1]);
    b[0] = !b[0];
    if (!(b[0])) goto line1206;
    return 0;
    goto line1206;
line1206:
    return 1207;
resume1207:
    goto line1208;
line1208:
    return 0;
}

int PSQStartSex(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=9 || f.size()!=1 || b.size()!=3) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[6]) return 0;
    if (cursor && j.integer("PSQSexSceneEpoch")!=i[7]) return 0;
    switch(cursor) {
    case 0: break;
    case 8: goto resume8;
    case 16: goto resume16;
    case 19: goto resume19;
    case 25: goto resume25;
    case 27: goto resume27;
    case 29: goto resume29;
    case 32: goto resume32;
    case 35: goto resume35;
    case 42: goto resume42;
    case 45: goto resume45;
    case 56: goto resume56;
    case 57: goto resume57;
    case 60: goto resume60;
    case 63: goto resume63;
    case 72: goto resume72;
    case 74: goto resume74;
    default: return 0;
    }
    i[1] = static_cast<int>(j.field("PSQSexSceneEpoch").GetSInt());
    b[0] = static_cast<bool>(j.field("UninstallPrepared").GetBool());
    if (b[0]) goto line4;
    b[0] = static_cast<bool>(j.field("UninstallCleanupBusy").GetBool());
line4:
    if (b[0]) goto line9;
    return 8;
resume8:
line9:
    if (!(b[0])) goto line12;
    return 0;
    goto line12;
line12:
    f[0] = runtime34::Global(j,"PlayerIsSuccubus");
    b[0] = f[0] == 1.0f;
    if (!(b[0])) goto line80;
    return 16;
resume16:
    return 19;
resume19:
    if (!(b[0])) goto line22;
    return 0;
    goto line22;
line22:
    return 25;
resume25:
    i[2] = static_cast<int>(i[3]);
    return 27;
resume27:
    j.field("SexTimer").SetFloat(static_cast<float>(f[0]));
    return 29;
resume29:
    b[0] = i[3] >= 0;
    if (!(b[0])) goto line79;
    return 32;
resume32:
    return 35;
resume35:
    b[0] = !b[0];
    if (!(b[0])) goto line39;
    b[1] = static_cast<bool>(true);
    goto line39;
line39:
    b[0] = i[2] == 1;
    if (!(b[0])) goto line47;
    return 42;
resume42:
    b[0] = i[3] == 0;
    if (!(b[0])) goto line46;
    return 45;
resume45:
    goto line46;
line46:
    goto line47;
line47:
    i[3] = IntOp(i[2],1,'-');
    i[4] = static_cast<int>(i[3]);
line49:
    b[0] = i[4] >= 0;
    if (!(b[0])) goto line78;
    i[5] = static_cast<int>(i[4]);
    return 56;
resume56:
    return 57;
resume57:
    if (!(b[1])) goto line61;
    return 60;
resume60:
    goto line61;
line61:
    return 63;
resume63:
    b[0] = !b[0];
    if (!(b[0])) goto line75;
    b[0] = i[1] == j.field("PSQSexSceneEpoch").GetSInt();
    b[0] = !b[0];
    if (!(b[0])) goto line70;
    return 0;
    goto line70;
line70:
    return 72;
resume72:
    return 74;
resume74:
    goto line75;
line75:
    i[3] = IntOp(i[4],1,'-');
    i[4] = static_cast<int>(i[3]);
    goto line49;
line78:
    goto line79;
line79:
    goto line80;
line80:
    return 0;
}

int PSQOrgasm(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=7 || f.size()!=1 || b.size()!=2) return 0;
    switch(cursor) {
    case 0: break;
    case 1: goto resume1;
    case 7: goto resume7;
    case 10: goto resume10;
    case 11: goto resume11;
    case 22: goto resume22;
    case 24: goto resume24;
    case 32: goto resume32;
    default: return 0;
    }
    return 1;
resume1:
    if (!(b[0])) goto line4;
    return 0;
    goto line4;
line4:
    i[1] = static_cast<int>(j.field("PSQSexSceneEpoch").GetSInt());
    i[2] = static_cast<int>(j.field("FastModeCallbackGeneration").GetSInt());
    return 7;
resume7:
    return 10;
resume10:
    return 11;
resume11:
    b[0] = !b[0];
    if (!(b[0])) goto line16;
    b[0] = i[1] == j.field("PSQSexSceneEpoch").GetSInt();
line16:
    if (!(b[0])) goto line20;
    b[0] = i[2] == j.field("FastModeCallbackGeneration").GetSInt();
line20:
    if (!(b[0])) goto line23;
    return 22;
resume22:
    goto line23;
line23:
    return 24;
resume24:
    b[0] = i[1] == j.field("PSQSexSceneEpoch").GetSInt();
    if (!(b[0])) goto line29;
    b[0] = i[2] == j.field("FastModeCallbackGeneration").GetSInt();
line29:
    if (!(b[0])) goto line34;
    if (!(j.field("FastMode").GetBool())) goto line33;
    return 32;
resume32:
    goto line33;
line33:
    goto line34;
line34:
    return 0;
}

int PSQOrgasmCore(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=12 || f.size()!=5 || b.size()!=14) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[9]) return 0;
    if (cursor && j.integer("PSQSexSceneEpoch")!=i[10]) return 0;
    if (j.integer("FastModeCallbackGeneration")!=i[11]) return 0;
    switch(cursor) {
    case 0: break;
    case 2: goto resume2;
    case 5: goto resume5;
    case 16: goto resume16;
    case 24: goto resume24;
    case 27: goto resume27;
    case 34: goto resume34;
    case 40: goto resume40;
    case 42: goto resume42;
    case 47: goto resume47;
    case 50: goto resume50;
    case 51: goto resume51;
    case 62: goto resume62;
    case 72: goto resume72;
    case 146: goto resume146;
    case 150: goto resume150;
    case 156: goto resume156;
    case 157: goto resume157;
    case 168: goto resume168;
    case 189: goto resume189;
    case 193: goto resume193;
    case 196: goto resume196;
    case 197: goto resume197;
    case 203: goto resume203;
    case 204: goto resume204;
    case 208: goto resume208;
    case 221: goto resume221;
    case 224: goto resume224;
    case 228: goto resume228;
    case 231: goto resume231;
    case 235: goto resume235;
    case 244: goto resume244;
    case 246: goto resume246;
    case 247: goto resume247;
    case 249: goto resume249;
    case 250: goto resume250;
    case 251: goto resume251;
    default: return 0;
    }
    i[1] = static_cast<int>(j.field("PSQSexSceneEpoch").GetSInt());
    return 2;
resume2:
    if (b[0]) goto line6;
    return 5;
resume5:
line6:
    if (b[0]) goto line9;
    b[0] = static_cast<bool>(j.field("UninstallPrepared").GetBool());
line9:
    if (b[0]) goto line12;
    b[0] = static_cast<bool>(j.field("UninstallCleanupBusy").GetBool());
line12:
    if (b[0]) goto line17;
    return 16;
resume16:
line17:
    if (!(b[0])) goto line20;
    return 0;
    goto line20;
line20:
    f[0] = runtime34::Global(j,"PlayerIsSuccubus");
    b[0] = f[0] == 1.0f;
    if (!(b[0])) goto line254;
    return 24;
resume24:
    return 27;
resume27:
    if (!(b[0])) goto line30;
    return 0;
    goto line30;
line30:
    return 34;
resume34:
    if (!(b[0])) goto line37;
    return 0;
    goto line37;
line37:
    return 40;
resume40:
    i[2] = static_cast<int>(i[3]);
    return 42;
resume42:
    b[0] = i[3] >= 0;
    if (!(b[0])) goto line253;
    b[0] = i[2] == 1;
    if (!(b[0])) goto line48;
    return 47;
resume47:
    goto line250;
line48:
    b[5] = static_cast<bool>(false);
    return 50;
resume50:
    return 51;
resume51:
    b[0] = b[0] == false;
    if (!(b[0])) goto line55;
    b[1] = static_cast<bool>(true);
    goto line55;
line55:
    if (!(b[1])) goto line143;
    i[3] = IntOp(i[2],1,'-');
    i[5] = static_cast<int>(i[3]);
line58:
    b[0] = i[5] >= 0;
    if (!(b[0])) goto line70;
    return 62;
resume62:
    if (!(b[0])) goto line67;
    i[4] = static_cast<int>(i[5]);
    i[3] = IntOp(i[5],100,'-');
    i[5] = static_cast<int>(i[3]);
    goto line67;
line67:
    i[3] = IntOp(i[5],1,'-');
    i[5] = static_cast<int>(i[3]);
    goto line58;
line70:
    return 72;
resume72:
    i[6] = static_cast<int>(i[3]);
    b[0] = i[6] == 1;
    if (b[0]) goto line78;
    b[0] = i[6] == 4;
line78:
    if (b[0]) goto line82;
    b[0] = i[6] == 5;
line82:
    if (b[0]) goto line86;
    b[0] = i[6] == 7;
line86:
    if (!(b[0])) goto line89;
    b[6] = static_cast<bool>(true);
    goto line89;
line89:
    b[0] = i[6] == 3;
    if (b[0]) goto line94;
    b[0] = i[6] == 5;
line94:
    if (b[0]) goto line98;
    b[0] = i[6] == 6;
line98:
    if (b[0]) goto line102;
    b[0] = i[6] == 7;
line102:
    if (!(b[0])) goto line105;
    b[7] = static_cast<bool>(true);
    goto line105;
line105:
    b[0] = i[6] == 2;
    if (b[0]) goto line110;
    b[0] = i[6] == 4;
line110:
    if (b[0]) goto line114;
    b[0] = i[6] == 6;
line114:
    if (b[0]) goto line118;
    b[0] = i[6] == 7;
line118:
    if (!(b[0])) goto line121;
    b[2] = static_cast<bool>(true);
    goto line121;
line121:
    b[0] = i[6] > 0;
    if (!(b[0])) goto line125;
    b[4] = static_cast<bool>(true);
    goto line125;
line125:
    if (!(j.field("EnableCumInflation").GetBool())) goto line142;
    b[0] = static_cast<bool>(b[6]);
    if (b[0]) goto line132;
    b[0] = static_cast<bool>(j.field("CumInflationAnal").GetBool());
    if (!(b[0])) goto line131;
    b[0] = static_cast<bool>(b[7]);
line131:
line132:
    if (b[0]) goto line138;
    b[0] = static_cast<bool>(j.field("CumInflationOral").GetBool());
    if (!(b[0])) goto line137;
    b[0] = static_cast<bool>(b[2]);
line137:
line138:
    if (!(b[0])) goto line141;
    b[3] = static_cast<bool>(true);
    goto line141;
line141:
    goto line142;
line142:
    goto line143;
line143:
    b[8] = static_cast<bool>(false);
    b[9] = static_cast<bool>(false);
    return 146;
resume146:
    if (!(b[0])) goto line149;
    b[8] = static_cast<bool>(true);
    goto line149;
line149:
    return 150;
resume150:
    if (!(b[0])) goto line153;
    b[9] = static_cast<bool>(true);
    goto line153;
line153:
    j.field("CumInflationValue").SetFloat(static_cast<float>(0.0f));
    return 156;
resume156:
    return 157;
resume157:
    f[1] = static_cast<float>(f[0]);
    if (!(j.field("FastMode").GetBool())) goto line161;
    f[1] = static_cast<float>(j.field("FastModeTime").GetFloat());
    goto line161;
line161:
    f[0] = f[1] * j.field("DrainValueMultipliers").GetFloat();
    f[3] = runtime34::Global(j,"SuccubusRank");
    f[3] = f[0] * f[3];
    f[2] = static_cast<float>(f[3]);
    if (!(j.field("UseArousalAtDrain").GetBool())) goto line178;
    return 168;
resume168:
    f[3] = static_cast<float>(i[3]);
    f[4] = static_cast<float>(f[3]);
    b[0] = f[4] < 50.0f;
    if (!(b[0])) goto line174;
    f[4] = static_cast<float>(50.0f);
    goto line174;
line174:
    f[3] = f[4] / 50.0f;
    f[3] = f[2] * f[3];
    f[2] = static_cast<float>(f[3]);
    goto line178;
line178:
    if (!(b[9])) goto line182;
    f[3] = f[2] * 2.0f;
    f[2] = static_cast<float>(f[3]);
    goto line182;
line182:
    i[3] = IntOp(i[2],1,'-');
    i[7] = static_cast<int>(i[3]);
line184:
    b[0] = i[7] >= 0;
    if (!(b[0])) goto line240;
    i[8] = static_cast<int>(i[7]);
    return 189;
resume189:
    b[0] = !b[0];
    if (!(b[0])) goto line237;
    return 193;
resume193:
    b[12] = static_cast<bool>(b[0]);
    return 196;
resume196:
    return 197;
resume197:
    b[0] = !b[0];
    if (!(b[0])) goto line201;
    b[11] = static_cast<bool>(true);
    goto line201;
line201:
    return 203;
resume203:
    return 204;
resume204:
    if (b[0]) goto line210;
    return 208;
resume208:
    b[0] = !b[0];
line210:
    if (!(b[0])) goto line213;
    b[10] = static_cast<bool>(true);
    goto line213;
line213:
    if (!(b[12])) goto line226;
    b[0] = i[1] == j.field("PSQSexSceneEpoch").GetSInt();
    b[0] = !b[0];
    if (!(b[0])) goto line219;
    return 0;
    goto line219;
line219:
    return 221;
resume221:
    if (!(b[0])) goto line225;
    return 224;
resume224:
    goto line225;
line225:
    goto line226;
line226:
    return 228;
resume228:
    if (!(b[0])) goto line232;
    return 231;
resume231:
    goto line232;
line232:
    if (!(j.field("EnableCaptive").GetBool())) goto line236;
    return 235;
resume235:
    goto line236;
line236:
    goto line237;
line237:
    i[3] = IntOp(i[7],1,'-');
    i[7] = static_cast<int>(i[3]);
    goto line184;
line240:
    if (!(b[3])) goto line245;
    return 244;
resume244:
    goto line245;
line245:
    return 246;
resume246:
    return 247;
resume247:
    return 249;
resume249:
    return 250;
resume250:
line250:
    return 251;
resume251:
    j.field("SexTimer").SetFloat(static_cast<float>(f[3]));
    goto line253;
line253:
    goto line254;
line254:
    return 0;
}

int PSQOrgasmSeparate(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=7 || f.size()!=1 || b.size()!=2) return 0;
    switch(cursor) {
    case 0: break;
    case 1: goto resume1;
    case 7: goto resume7;
    case 10: goto resume10;
    case 11: goto resume11;
    case 22: goto resume22;
    case 24: goto resume24;
    case 32: goto resume32;
    default: return 0;
    }
    return 1;
resume1:
    if (!(b[0])) goto line4;
    return 0;
    goto line4;
line4:
    i[1] = static_cast<int>(j.field("PSQSexSceneEpoch").GetSInt());
    i[2] = static_cast<int>(j.field("FastModeCallbackGeneration").GetSInt());
    return 7;
resume7:
    return 10;
resume10:
    return 11;
resume11:
    b[0] = !b[0];
    if (!(b[0])) goto line16;
    b[0] = i[1] == j.field("PSQSexSceneEpoch").GetSInt();
line16:
    if (!(b[0])) goto line20;
    b[0] = i[2] == j.field("FastModeCallbackGeneration").GetSInt();
line20:
    if (!(b[0])) goto line23;
    return 22;
resume22:
    goto line23;
line23:
    return 24;
resume24:
    b[0] = i[1] == j.field("PSQSexSceneEpoch").GetSInt();
    if (!(b[0])) goto line29;
    b[0] = i[2] == j.field("FastModeCallbackGeneration").GetSInt();
line29:
    if (!(b[0])) goto line34;
    if (!(j.field("FastMode").GetBool())) goto line33;
    return 32;
resume32:
    goto line33;
line33:
    goto line34;
line34:
    return 0;
}

int PSQOrgasmSeparateCore(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=12 || f.size()!=5 || b.size()!=14) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[9]) return 0;
    if (cursor && j.integer("PSQSexSceneEpoch")!=i[10]) return 0;
    if (j.integer("FastModeCallbackGeneration")!=i[11]) return 0;
    switch(cursor) {
    case 0: break;
    case 8: goto resume8;
    case 10: goto resume10;
    case 13: goto resume13;
    case 18: goto resume18;
    case 26: goto resume26;
    case 29: goto resume29;
    case 36: goto resume36;
    case 42: goto resume42;
    case 44: goto resume44;
    case 49: goto resume49;
    case 52: goto resume52;
    case 53: goto resume53;
    case 64: goto resume64;
    case 74: goto resume74;
    case 148: goto resume148;
    case 152: goto resume152;
    case 158: goto resume158;
    case 159: goto resume159;
    case 171: goto resume171;
    case 192: goto resume192;
    case 196: goto resume196;
    case 199: goto resume199;
    case 200: goto resume200;
    case 206: goto resume206;
    case 207: goto resume207;
    case 211: goto resume211;
    case 224: goto resume224;
    case 227: goto resume227;
    case 231: goto resume231;
    case 234: goto resume234;
    case 238: goto resume238;
    case 247: goto resume247;
    case 249: goto resume249;
    case 250: goto resume250;
    case 252: goto resume252;
    case 253: goto resume253;
    case 254: goto resume254;
    default: return 0;
    }
    i[1] = static_cast<int>(j.field("PSQSexSceneEpoch").GetSInt());
    b[0] = static_cast<bool>(j.field("UninstallPrepared").GetBool());
    if (b[0]) goto line4;
    b[0] = static_cast<bool>(j.field("UninstallCleanupBusy").GetBool());
line4:
    if (!(b[0])) goto line7;
    return 0;
    goto line7;
line7:
    return 8;
resume8:
    if (!(b[0])) goto line12;
    return 10;
resume10:
    return 0;
    goto line12;
line12:
    return 13;
resume13:
    b[0] = !b[0];
    if (b[0]) goto line19;
    return 18;
resume18:
line19:
    if (!(b[0])) goto line22;
    return 0;
    goto line22;
line22:
    f[0] = runtime34::Global(j,"PlayerIsSuccubus");
    b[0] = f[0] == 1.0f;
    if (!(b[0])) goto line257;
    return 26;
resume26:
    return 29;
resume29:
    if (!(b[0])) goto line32;
    return 0;
    goto line32;
line32:
    return 36;
resume36:
    if (!(b[0])) goto line39;
    return 0;
    goto line39;
line39:
    return 42;
resume42:
    i[2] = static_cast<int>(i[3]);
    return 44;
resume44:
    b[0] = i[3] >= 0;
    if (!(b[0])) goto line256;
    b[0] = i[2] == 1;
    if (!(b[0])) goto line50;
    return 49;
resume49:
    goto line253;
line50:
    b[5] = static_cast<bool>(false);
    return 52;
resume52:
    return 53;
resume53:
    b[0] = b[0] == false;
    if (!(b[0])) goto line57;
    b[1] = static_cast<bool>(true);
    goto line57;
line57:
    if (!(b[1])) goto line145;
    i[3] = IntOp(i[2],1,'-');
    i[5] = static_cast<int>(i[3]);
line60:
    b[0] = i[5] >= 0;
    if (!(b[0])) goto line72;
    return 64;
resume64:
    if (!(b[0])) goto line69;
    i[4] = static_cast<int>(i[5]);
    i[3] = IntOp(i[5],100,'-');
    i[5] = static_cast<int>(i[3]);
    goto line69;
line69:
    i[3] = IntOp(i[5],1,'-');
    i[5] = static_cast<int>(i[3]);
    goto line60;
line72:
    return 74;
resume74:
    i[6] = static_cast<int>(i[3]);
    b[0] = i[6] == 1;
    if (b[0]) goto line80;
    b[0] = i[6] == 4;
line80:
    if (b[0]) goto line84;
    b[0] = i[6] == 5;
line84:
    if (b[0]) goto line88;
    b[0] = i[6] == 7;
line88:
    if (!(b[0])) goto line91;
    b[6] = static_cast<bool>(true);
    goto line91;
line91:
    b[0] = i[6] == 3;
    if (b[0]) goto line96;
    b[0] = i[6] == 5;
line96:
    if (b[0]) goto line100;
    b[0] = i[6] == 6;
line100:
    if (b[0]) goto line104;
    b[0] = i[6] == 7;
line104:
    if (!(b[0])) goto line107;
    b[7] = static_cast<bool>(true);
    goto line107;
line107:
    b[0] = i[6] == 2;
    if (b[0]) goto line112;
    b[0] = i[6] == 4;
line112:
    if (b[0]) goto line116;
    b[0] = i[6] == 6;
line116:
    if (b[0]) goto line120;
    b[0] = i[6] == 7;
line120:
    if (!(b[0])) goto line123;
    b[2] = static_cast<bool>(true);
    goto line123;
line123:
    b[0] = i[6] > 0;
    if (!(b[0])) goto line127;
    b[4] = static_cast<bool>(true);
    goto line127;
line127:
    if (!(j.field("EnableCumInflation").GetBool())) goto line144;
    b[0] = static_cast<bool>(b[6]);
    if (b[0]) goto line134;
    b[0] = static_cast<bool>(j.field("CumInflationAnal").GetBool());
    if (!(b[0])) goto line133;
    b[0] = static_cast<bool>(b[7]);
line133:
line134:
    if (b[0]) goto line140;
    b[0] = static_cast<bool>(j.field("CumInflationOral").GetBool());
    if (!(b[0])) goto line139;
    b[0] = static_cast<bool>(b[2]);
line139:
line140:
    if (!(b[0])) goto line143;
    b[3] = static_cast<bool>(true);
    goto line143;
line143:
    goto line144;
line144:
    goto line145;
line145:
    b[8] = static_cast<bool>(false);
    b[9] = static_cast<bool>(false);
    return 148;
resume148:
    if (!(b[0])) goto line151;
    b[8] = static_cast<bool>(true);
    goto line151;
line151:
    return 152;
resume152:
    if (!(b[0])) goto line155;
    b[9] = static_cast<bool>(true);
    goto line155;
line155:
    j.field("CumInflationValue").SetFloat(static_cast<float>(0.0f));
    return 158;
resume158:
    return 159;
resume159:
    f[0] = f[0] - j.field("SexTimer").GetFloat();
    f[1] = static_cast<float>(f[0]);
    if (!(j.field("FastMode").GetBool())) goto line164;
    f[1] = static_cast<float>(j.field("FastModeTime").GetFloat());
    goto line164;
line164:
    f[0] = f[1] * j.field("DrainValueMultipliers").GetFloat();
    f[3] = runtime34::Global(j,"SuccubusRank");
    f[3] = f[0] * f[3];
    f[2] = static_cast<float>(f[3]);
    if (!(j.field("UseArousalAtDrain").GetBool())) goto line181;
    return 171;
resume171:
    f[3] = static_cast<float>(i[3]);
    f[4] = static_cast<float>(f[3]);
    b[0] = f[4] < 50.0f;
    if (!(b[0])) goto line177;
    f[4] = static_cast<float>(50.0f);
    goto line177;
line177:
    f[3] = f[4] / 50.0f;
    f[3] = f[2] * f[3];
    f[2] = static_cast<float>(f[3]);
    goto line181;
line181:
    if (!(b[9])) goto line185;
    f[3] = f[2] * 2.0f;
    f[2] = static_cast<float>(f[3]);
    goto line185;
line185:
    i[3] = IntOp(i[2],1,'-');
    i[7] = static_cast<int>(i[3]);
line187:
    b[0] = i[7] >= 0;
    if (!(b[0])) goto line243;
    i[8] = static_cast<int>(i[7]);
    return 192;
resume192:
    b[0] = !b[0];
    if (!(b[0])) goto line240;
    return 196;
resume196:
    b[12] = static_cast<bool>(b[0]);
    return 199;
resume199:
    return 200;
resume200:
    b[0] = !b[0];
    if (!(b[0])) goto line204;
    b[11] = static_cast<bool>(true);
    goto line204;
line204:
    return 206;
resume206:
    return 207;
resume207:
    if (b[0]) goto line213;
    return 211;
resume211:
    b[0] = !b[0];
line213:
    if (!(b[0])) goto line216;
    b[10] = static_cast<bool>(true);
    goto line216;
line216:
    if (!(b[12])) goto line229;
    b[0] = i[1] == j.field("PSQSexSceneEpoch").GetSInt();
    b[0] = !b[0];
    if (!(b[0])) goto line222;
    return 0;
    goto line222;
line222:
    return 224;
resume224:
    if (!(b[0])) goto line228;
    return 227;
resume227:
    goto line228;
line228:
    goto line229;
line229:
    return 231;
resume231:
    if (!(b[0])) goto line235;
    return 234;
resume234:
    goto line235;
line235:
    if (!(j.field("EnableCaptive").GetBool())) goto line239;
    return 238;
resume238:
    goto line239;
line239:
    goto line240;
line240:
    i[3] = IntOp(i[7],1,'-');
    i[7] = static_cast<int>(i[3]);
    goto line187;
line243:
    if (!(b[3])) goto line248;
    return 247;
resume247:
    goto line248;
line248:
    return 249;
resume249:
    return 250;
resume250:
    return 252;
resume252:
    return 253;
resume253:
line253:
    return 254;
resume254:
    j.field("SexTimer").SetFloat(static_cast<float>(f[3]));
    goto line256;
line256:
    goto line257;
line257:
    return 0;
}

int PSQEndSex(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=9 || f.size()!=1 || b.size()!=2) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[6]) return 0;
    if (cursor && j.integer("PSQSexSceneEpoch")!=i[7]) return 0;
    if (j.integer("FastModeCallbackGeneration")!=i[8]) return 0;
    switch(cursor) {
    case 0: break;
    case 8: goto resume8;
    case 16: goto resume16;
    case 19: goto resume19;
    case 27: goto resume27;
    case 29: goto resume29;
    case 40: goto resume40;
    case 55: goto resume55;
    case 63: goto resume63;
    case 65: goto resume65;
    case 71: goto resume71;
    case 73: goto resume73;
    case 75: goto resume75;
    case 84: goto resume84;
    case 92: goto resume92;
    default: return 0;
    }
    i[1] = static_cast<int>(j.field("PSQSexSceneEpoch").GetSInt());
    b[0] = static_cast<bool>(j.field("UninstallPrepared").GetBool());
    if (b[0]) goto line4;
    b[0] = static_cast<bool>(j.field("UninstallCleanupBusy").GetBool());
line4:
    if (b[0]) goto line9;
    return 8;
resume8:
line9:
    if (!(b[0])) goto line12;
    return 0;
    goto line12;
line12:
    f[0] = runtime34::Global(j,"PlayerIsSuccubus");
    b[0] = f[0] == 1.0f;
    if (!(b[0])) goto line94;
    return 16;
resume16:
    return 19;
resume19:
    if (!(b[0])) goto line22;
    return 0;
    goto line22;
line22:
    return 27;
resume27:
    if (!(b[0])) goto line57;
    return 29;
resume29:
    i[2] = static_cast<int>(0);
line30:
    b[0] = static_cast<bool>(j.field("PPlusSettlementBusy").GetBool());
    if (b[0]) goto line34;
    b[0] = j.field("PPlusCallbacksPending").GetSInt() > 0;
line34:
    if (!(b[0])) goto line38;
    b[0] = i[2] < 200;
line38:
    if (!(b[0])) goto line43;
    return 40;
resume40:
    i[3] = IntOp(i[2],1,'+');
    i[2] = static_cast<int>(i[3]);
    goto line30;
line43:
    b[0] = j.field("PPlusThreadID").GetSInt() == i[0];
    if (!(b[0])) goto line47;
    j.field("PPlusSceneClosed").SetBool(static_cast<bool>(true));
    goto line47;
line47:
    b[0] = static_cast<bool>(j.field("PPlusSettlementBusy").GetBool());
    if (b[0]) goto line51;
    b[0] = j.field("PPlusCallbacksPending").GetSInt() > 0;
line51:
    if (!(b[0])) goto line56;
    return 55;
resume55:
    goto line56;
line56:
    goto line57;
line57:
    b[0] = i[1] == j.field("PSQSexSceneEpoch").GetSInt();
    b[0] = !b[0];
    if (!(b[0])) goto line62;
    return 0;
    goto line62;
line62:
    return 63;
resume63:
    i[4] = static_cast<int>(i[3]);
    return 65;
resume65:
    i[3] = IntOp(i[3],1,'-');
    i[5] = static_cast<int>(i[3]);
line67:
    b[0] = i[5] >= 0;
    if (!(b[0])) goto line88;
    return 71;
resume71:
    return 73;
resume73:
    return 75;
resume75:
    b[0] = !b[0];
    if (!(b[0])) goto line85;
    b[0] = i[1] == j.field("PSQSexSceneEpoch").GetSInt();
    b[0] = !b[0];
    if (!(b[0])) goto line82;
    return 0;
    goto line82;
line82:
    return 84;
resume84:
    goto line85;
line85:
    i[3] = IntOp(i[5],1,'-');
    i[5] = static_cast<int>(i[3]);
    goto line67;
line88:
    b[0] = Remove(j,j.prop<RE::SpellItem>("PSQLureCastSpell"));
    b[0] = j.field("FishCount").GetSInt() > 1;
    if (!(b[0])) goto line93;
    return 92;
resume92:
    goto line93;
line93:
    goto line94;
line94:
    return 0;
}

int ResetPSQSexSceneState(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=5 || f.size()!=1 || b.size()!=2) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[2]) return 0;
    switch(cursor) {
    case 0: break;
    case 3: goto resume3;
    case 4: goto resume4;
    case 6: goto resume6;
    case 14: goto resume14;
    case 18: goto resume18;
    case 23: goto resume23;
    case 25: goto resume25;
    case 27: goto resume27;
    case 29: goto resume29;
    case 31: goto resume31;
    case 33: goto resume33;
    case 35: goto resume35;
    case 46: goto resume46;
    default: return 0;
    }
    i[0] = IntOp(j.field("PSQSexSceneEpoch").GetSInt(),1,'+');
    j.field("PSQSexSceneEpoch").SetSInt(static_cast<int>(i[0]));
    return 3;
resume3:
    return 4;
resume4:
    j.field("PPlusSceneClosed").SetBool(static_cast<bool>(true));
    return 6;
resume6:
    i[0] = IntOp(i[0],1,'-');
    i[1] = static_cast<int>(i[0]);
line8:
    b[0] = i[1] >= 0;
    if (!(b[0])) goto line39;
    return 14;
resume14:
    b[0] = !b[0];
    if (!(b[0])) goto line20;
    return 18;
resume18:
    b[0] = !b[0];
line20:
    if (!(b[0])) goto line36;
    return 23;
resume23:
    return 25;
resume25:
    return 27;
resume27:
    return 29;
resume29:
    return 31;
resume31:
    return 33;
resume33:
    return 35;
resume35:
    goto line36;
line36:
    i[0] = IntOp(i[1],1,'-');
    i[1] = static_cast<int>(i[0]);
    goto line8;
line39:
    j.field("PPlusThreadID").SetSInt(static_cast<int>(-1));
    j.field("PPlusSettlementBusy").SetBool(static_cast<bool>(false));
    j.field("PPlusCallbacksPending").SetSInt(static_cast<int>(0));
    return 46;
resume46:
    j.field("SexTimer").SetFloat(static_cast<float>(f[0]));
    return 0;
}

int BeginPPlusScene(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=5 || f.size()!=1 || b.size()!=2) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[2]) return 0;
    switch(cursor) {
    case 0: break;
    case 1: goto resume1;
    case 6: goto resume6;
    case 9: goto resume9;
    case 10: goto resume10;
    default: return 0;
    }
    return 1;
resume1:
    j.field("PPlusThreadID").SetSInt(static_cast<int>(i[0]));
    j.field("PPlusSceneClosed").SetBool(static_cast<bool>(false));
    return 6;
resume6:
    return 9;
resume9:
    return 10;
resume10:
    return 0;
}

int PSQPPlusOrgasm(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=7 || f.size()!=1 || b.size()!=2) return 0;
    switch(cursor) {
    case 0: break;
    case 1: goto resume1;
    case 6: goto resume6;
    case 17: goto resume17;
    case 31: goto resume31;
    case 36: goto resume36;
    case 39: goto resume39;
    case 42: goto resume42;
    case 53: goto resume53;
    case 64: goto resume64;
    case 72: goto resume72;
    default: return 0;
    }
    return 1;
resume1:
    if (!(b[0])) goto line4;
    return 0;
    goto line4;
line4:
    i[1] = static_cast<int>(j.field("PSQSexSceneEpoch").GetSInt());
    return 6;
resume6:
    b[0] = !b[0];
    if (b[0]) goto line10;
    b[0] = static_cast<bool>(j.field("UninstallPrepared").GetBool());
line10:
    if (b[0]) goto line13;
    b[0] = static_cast<bool>(j.field("UninstallCleanupBusy").GetBool());
line13:
    if (b[0]) goto line18;
    return 17;
resume17:
line18:
    if (b[0]) goto line24;
    i[2] = static_cast<int>(runtime34::Global(j,"PlayerIsSuccubus"));
    b[0] = i[2] == 1;
    b[0] = !b[0];
line24:
    if (!(b[0])) goto line27;
    return 0;
    goto line27;
line27:
    return 31;
resume31:
    if (!(b[0])) goto line34;
    return 0;
    goto line34;
line34:
    i[3] = static_cast<int>(j.field("FastModeCallbackGeneration").GetSInt());
    return 36;
resume36:
    return 39;
resume39:
    i[2] = IntOp(j.field("PPlusCallbacksPending").GetSInt(),1,'+');
    j.field("PPlusCallbacksPending").SetSInt(static_cast<int>(i[2]));
    return 42;
resume42:
    b[0] = !b[0];
    if (!(b[0])) goto line47;
    b[0] = i[1] == j.field("PSQSexSceneEpoch").GetSInt();
line47:
    if (!(b[0])) goto line51;
    b[0] = i[3] == j.field("FastModeCallbackGeneration").GetSInt();
line51:
    if (!(b[0])) goto line54;
    return 53;
resume53:
    goto line54;
line54:
    b[0] = i[1] == j.field("PSQSexSceneEpoch").GetSInt();
    if (!(b[0])) goto line59;
    b[0] = j.field("PPlusCallbacksPending").GetSInt() > 0;
line59:
    if (!(b[0])) goto line63;
    i[2] = IntOp(j.field("PPlusCallbacksPending").GetSInt(),1,'-');
    j.field("PPlusCallbacksPending").SetSInt(static_cast<int>(i[2]));
    goto line63;
line63:
    return 64;
resume64:
    b[0] = i[1] == j.field("PSQSexSceneEpoch").GetSInt();
    if (!(b[0])) goto line69;
    b[0] = i[3] == j.field("FastModeCallbackGeneration").GetSInt();
line69:
    if (!(b[0])) goto line74;
    if (!(j.field("FastMode").GetBool())) goto line73;
    return 72;
resume72:
    goto line73;
line73:
    goto line74;
line74:
    return 0;
}

int ProcessPPlusOrgasm(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=10 || f.size()!=2 || b.size()!=5) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[7]) return 0;
    if (cursor && j.integer("PSQSexSceneEpoch")!=i[8]) return 0;
    switch(cursor) {
    case 0: break;
    case 2: goto resume2;
    case 14: goto resume14;
    case 17: goto resume17;
    case 23: goto resume23;
    case 27: goto resume27;
    case 33: goto resume33;
    case 35: goto resume35;
    case 37: goto resume37;
    case 41: goto resume41;
    case 44: goto resume44;
    case 46: goto resume46;
    case 54: goto resume54;
    case 67: goto resume67;
    case 88: goto resume88;
    case 92: goto resume92;
    default: return 0;
    }
    i[1] = static_cast<int>(j.field("FastModeCallbackGeneration").GetSInt());
    return 2;
resume2:
    if (!(b[0])) goto line5;
    return 0;
    goto line5;
line5:
    i[2] = static_cast<int>(j.field("PSQSexSceneEpoch").GetSInt());
    b[0] = j.field("PPlusThreadID").GetSInt() == i[0];
    if (!(b[0])) goto line10;
    b[0] = static_cast<bool>(j.field("PPlusSceneClosed").GetBool());
line10:
    if (!(b[0])) goto line13;
    return 0;
    goto line13;
line13:
    return 14;
resume14:
    return 17;
resume17:
    if (!(b[0])) goto line20;
    return 0;
    goto line20;
line20:
    return 23;
resume23:
    b[0] = i[3] < 0;
    if (b[0]) goto line29;
    return 27;
resume27:
    b[0] = i[3] < 0;
line29:
    if (!(b[0])) goto line32;
    return 0;
    goto line32;
line32:
    return 33;
resume33:
    i[4] = static_cast<int>(i[3]);
    return 35;
resume35:
    f[0] = static_cast<float>(f[1]);
    return 37;
resume37:
    b[1] = static_cast<bool>(b[0]);
    i[5] = static_cast<int>(0);
    if (!(b[1])) goto line43;
    return 41;
resume41:
    i[5] = static_cast<int>(i[3]);
    goto line43;
line43:
    return 44;
resume44:
    b[2] = static_cast<bool>(b[0]);
    return 46;
resume46:
    b[3] = static_cast<bool>(b[0]);
    i[6] = static_cast<int>(0);
line48:
    b[0] = static_cast<bool>(j.field("PPlusSettlementBusy").GetBool());
    if (!(b[0])) goto line52;
    b[0] = i[6] < 100;
line52:
    if (!(b[0])) goto line57;
    return 54;
resume54:
    i[3] = IntOp(i[6],1,'+');
    i[6] = static_cast<int>(i[3]);
    goto line48;
line57:
    b[0] = i[2] == j.field("PSQSexSceneEpoch").GetSInt();
    b[0] = !b[0];
    if (b[0]) goto line64;
    b[0] = i[1] == j.field("FastModeCallbackGeneration").GetSInt();
    b[0] = !b[0];
line64:
    if (b[0]) goto line68;
    return 67;
resume67:
line68:
    if (b[0]) goto line71;
    b[0] = static_cast<bool>(j.field("PPlusSettlementBusy").GetBool());
line71:
    if (b[0]) goto line74;
    b[0] = static_cast<bool>(j.field("UninstallPrepared").GetBool());
line74:
    if (b[0]) goto line77;
    b[0] = static_cast<bool>(j.field("UninstallCleanupBusy").GetBool());
line77:
    if (b[0]) goto line84;
    b[0] = j.field("PPlusThreadID").GetSInt() == i[0];
    if (!(b[0])) goto line83;
    b[0] = static_cast<bool>(j.field("PPlusSceneClosed").GetBool());
line83:
line84:
    if (!(b[0])) goto line90;
    return 88;
resume88:
    return 0;
    goto line90;
line90:
    j.field("PPlusSettlementBusy").SetBool(static_cast<bool>(true));
    return 92;
resume92:
    b[0] = i[2] == j.field("PSQSexSceneEpoch").GetSInt();
    if (!(b[0])) goto line96;
    j.field("PPlusSettlementBusy").SetBool(static_cast<bool>(false));
    goto line96;
line96:
    return 0;
}

int SettlePPlusOrgasm(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=10 || f.size()!=6 || b.size()!=11) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[7]) return 0;
    if (cursor && j.integer("PSQSexSceneEpoch")!=i[8]) return 0;
    if (j.integer("FastModeCallbackGeneration")!=i[9]) return 0;
    switch(cursor) {
    case 0: break;
    case 1: goto resume1;
    case 12: goto resume12;
    case 16: goto resume16;
    case 27: goto resume27;
    case 33: goto resume33;
    case 37: goto resume37;
    case 39: goto resume39;
    case 59: goto resume59;
    case 61: goto resume61;
    case 64: goto resume64;
    case 112: goto resume112;
    case 129: goto resume129;
    case 130: goto resume130;
    case 137: goto resume137;
    case 139: goto resume139;
    case 142: goto resume142;
    case 144: goto resume144;
    case 147: goto resume147;
    case 156: goto resume156;
    case 158: goto resume158;
    case 159: goto resume159;
    case 161: goto resume161;
    case 162: goto resume162;
    case 177: goto resume177;
    default: return 0;
    }
    return 1;
resume1:
    if (!(b[3])) goto line4;
    return 0;
    goto line4;
line4:
    i[3] = static_cast<int>(j.field("PSQSexSceneEpoch").GetSInt());
    i[4] = static_cast<int>(runtime34::Global(j,"PlayerIsSuccubus"));
    b[3] = i[4] == 1;
    b[3] = !b[3];
    if (!(b[3])) goto line11;
    return 0;
    goto line11;
line11:
    return 12;
resume12:
    b[3] = i[4] < 0;
    if (b[3]) goto line18;
    return 16;
resume16:
    b[3] = i[4] < 0;
line18:
    if (!(b[3])) goto line21;
    return 0;
    goto line21;
line21:
    b[3] = j.field("PPlusThreadID").GetSInt() == i[0];
    b[3] = !b[3];
    if (b[3]) goto line30;
    return 27;
resume27:
    b[3] = i[4] == i[5];
    b[3] = !b[3];
line30:
    if (b[3]) goto line35;
    return 33;
resume33:
    b[3] = i[5] < 0;
line35:
    if (!(b[3])) goto line38;
    return 37;
resume37:
    goto line38;
line38:
    return 39;
resume39:
    i[6] = static_cast<int>(i[5]);
    if (!ClaimOrgasm(j,subject,i[3],i[0],i[6],i[1],f[0],f[1])) return 0;
    return 59;
resume59:
    if (!(b[3])) goto line67;
    return 61;
resume61:
    b[3] = i[5] == 1;
    if (!(b[3])) goto line65;
    return 64;
resume64:
    goto line65;
line65:
    return 0;
    goto line67;
line67:
    i[5] = i[2] & 1;
    b[3] = i[5] == 0;
    b[3] = !b[3];
    b[4] = static_cast<bool>(b[3]);
    i[5] = i[2] & 2;
    b[3] = i[5] == 0;
    b[3] = !b[3];
    b[5] = static_cast<bool>(b[3]);
    i[5] = i[2] & 4;
    b[3] = i[5] == 0;
    b[3] = !b[3];
    b[6] = static_cast<bool>(b[3]);
    b[3] = static_cast<bool>(b[0]);
    if (!(b[3])) goto line84;
    b[3] = i[2] == 0;
    b[3] = !b[3];
line84:
    b[7] = static_cast<bool>(b[3]);
    b[8] = static_cast<bool>(false);
    b[3] = static_cast<bool>(j.field("EnableCumInflation").GetBool());
    if (!(b[3])) goto line101;
    b[3] = static_cast<bool>(b[4]);
    if (b[3]) goto line94;
    b[3] = static_cast<bool>(b[5]);
    if (!(b[3])) goto line93;
    b[3] = static_cast<bool>(j.field("CumInflationAnal").GetBool());
line93:
line94:
    if (b[3]) goto line100;
    b[3] = static_cast<bool>(b[6]);
    if (!(b[3])) goto line99;
    b[3] = static_cast<bool>(j.field("CumInflationOral").GetBool());
line99:
line100:
line101:
    b[9] = static_cast<bool>(b[3]);
    if (!(j.field("FastMode").GetBool())) goto line105;
    f[1] = static_cast<float>(j.field("FastModeTime").GetFloat());
    goto line105;
line105:
    f[2] = f[1] * j.field("DrainValueMultipliers").GetFloat();
    f[4] = runtime34::Global(j,"SuccubusRank");
    f[4] = f[2] * f[4];
    f[3] = static_cast<float>(f[4]);
    if (!(j.field("UseArousalAtDrain").GetBool())) goto line122;
    return 112;
resume112:
    f[4] = static_cast<float>(i[5]);
    f[5] = static_cast<float>(f[4]);
    b[3] = f[5] < 50.0f;
    if (!(b[3])) goto line118;
    f[5] = static_cast<float>(50.0f);
    goto line118;
line118:
    f[4] = f[5] / 50.0f;
    f[4] = f[3] * f[4];
    f[3] = static_cast<float>(f[4]);
    goto line122;
line122:
    if (!(b[2])) goto line126;
    f[4] = f[3] * 2.0f;
    f[3] = static_cast<float>(f[4]);
    goto line126;
line126:
    j.field("CumInflationValue").SetFloat(static_cast<float>(0.0f));
    return 129;
resume129:
    return 130;
resume130:
    if (!(b[3])) goto line141;
    b[3] = i[3] == j.field("PSQSexSceneEpoch").GetSInt();
    b[3] = !b[3];
    if (!(b[3])) goto line136;
    return 0;
    goto line136;
line136:
    return 137;
resume137:
    if (!(b[3])) goto line140;
    return 139;
resume139:
    goto line140;
line140:
    goto line141;
line141:
    return 142;
resume142:
    if (!(b[3])) goto line145;
    return 144;
resume144:
    goto line145;
line145:
    if (!(j.field("EnableCaptive").GetBool())) goto line148;
    return 147;
resume147:
    goto line148;
line148:
    b[3] = static_cast<bool>(b[9]);
    if (!(b[3])) goto line152;
    b[3] = j.field("CumInflationValue").GetFloat() > 0.0f;
line152:
    if (!(b[3])) goto line157;
    return 156;
resume156:
    goto line157;
line157:
    return 158;
resume158:
    return 159;
resume159:
    return 161;
resume161:
    return 162;
resume162:
    return 177;
resume177:
    return 0;
}

int ResetFastModeEndState(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=6 || f.size()!=1 || b.size()!=3) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[3]) return 0;
    switch(cursor) {
    case 0: break;
    case 13: goto resume13;
    case 17: goto resume17;
    case 21: goto resume21;
    case 24: goto resume24;
    case 31: goto resume31;
    default: return 0;
    }
    if (!(b[0])) goto line14;
    i[0] = static_cast<int>(j.field("FastModeCallbackGeneration").GetSInt());
    i[1] = static_cast<int>(j.field("PSQSexSceneEpoch").GetSInt());
    i[2] = IntOp(j.field("FastModeCallbackGeneration").GetSInt(),1,'+');
    j.field("FastModeCallbackGeneration").SetSInt(static_cast<int>(i[2]));
    return 13;
resume13:
    goto line14;
line14:
    i[2] = IntOp(j.field("FastModeSceneSerial").GetSInt(),1,'+');
    j.field("FastModeSceneSerial").SetSInt(static_cast<int>(i[2]));
    return 17;
resume17:
    b[1] = !b[1];
    if (!(b[1])) goto line25;
    return 21;
resume21:
    return 24;
resume24:
    goto line25;
line25:
    return 31;
resume31:
    return 0;
}

int TryEndExhaustedFastScene(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=8 || f.size()!=1 || b.size()!=2) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[5]) return 0;
    if (cursor && j.integer("PSQSexSceneEpoch")!=i[6]) return 0;
    if (j.integer("FastModeCallbackGeneration")!=i[7]) return 0;
    switch(cursor) {
    case 0: break;
    case 15: goto resume15;
    case 20: goto resume20;
    case 30: goto resume30;
    case 34: goto resume34;
    case 52: goto resume52;
    case 55: goto resume55;
    case 58: goto resume58;
    case 59: goto resume59;
    case 64: goto resume64;
    case 71: goto resume71;
    case 76: goto resume76;
    case 96: goto resume96;
    case 99: goto resume99;
    case 118: goto resume118;
    case 119: goto resume119;
    case 123: goto resume123;
    case 124: goto resume124;
    case 129: goto resume129;
    case 135: goto resume135;
    case 148: goto resume148;
    case 158: goto resume158;
    case 161: goto resume161;
    case 180: goto resume180;
    case 183: goto resume183;
    case 184: goto resume184;
    case 188: goto resume188;
    case 194: goto resume194;
    case 204: goto resume204;
    case 210: goto resume210;
    case 215: goto resume215;
    case 230: goto resume230;
    case 238: goto resume238;
    case 240: goto resume240;
    case 243: goto resume243;
    case 268: goto resume268;
    case 270: goto resume270;
    case 273: goto resume273;
    case 274: goto resume274;
    case 278: goto resume278;
    case 279: goto resume279;
    case 284: goto resume284;
    case 290: goto resume290;
    case 300: goto resume300;
    case 302: goto resume302;
    case 305: goto resume305;
    case 312: goto resume312;
    case 318: goto resume318;
    default: return 0;
    }
    b[0] = !j.field("FastMode").GetBool();
    if (b[0]) goto line5;
    b[0] = !j.field("EnableDrain").GetBool();
line5:
    if (b[0]) goto line8;
    b[0] = static_cast<bool>(j.field("UninstallPrepared").GetBool());
line8:
    if (b[0]) goto line11;
    b[0] = static_cast<bool>(j.field("UninstallCleanupBusy").GetBool());
line11:
    if (b[0]) goto line16;
    return 15;
resume15:
line16:
    if (b[0]) goto line21;
    return 20;
resume20:
line21:
    if (!(b[0])) goto line24;
    return 0;
    goto line24;
line24:
    i[3] = static_cast<int>(runtime34::Global(j,"PlayerIsSuccubus"));
    b[0] = i[3] == 1;
    b[0] = !b[0];
    if (b[0]) goto line31;
    return 30;
resume30:
line31:
    if (b[0]) goto line36;
    return 34;
resume34:
    b[0] = i[3] > 0;
line36:
    if (b[0]) goto line39;
    b[0] = static_cast<bool>(j.field("PPlusSettlementBusy").GetBool());
line39:
    if (b[0]) goto line43;
    b[0] = j.field("PPlusCallbacksPending").GetSInt() > 0;
line43:
    if (!(b[0])) goto line46;
    return 0;
    goto line46;
line46:
    b[0] = runtime34::SceneCurrent(j,i[0],i[1],i[2]);
    b[0] = !b[0];
    if (!(b[0])) goto line51;
    return 0;
    goto line51;
line51:
    return 52;
resume52:
    return 55;
resume55:
    if (b[0]) goto line61;
    return 58;
resume58:
    return 59;
resume59:
    b[0] = !b[0];
line61:
    if (b[0]) goto line66;
    return 64;
resume64:
    b[0] = !b[0];
line66:
    if (!(b[0])) goto line69;
    return 0;
    goto line69;
line69:
    return 71;
resume71:
    b[0] = !b[0];
    if (!(b[0])) goto line75;
    return 0;
    goto line75;
line75:
    return 76;
resume76:
    b[0] = !j.field("FastMode").GetBool();
    if (b[0]) goto line81;
    b[0] = !j.field("EnableDrain").GetBool();
line81:
    if (b[0]) goto line84;
    b[0] = static_cast<bool>(j.field("UninstallPrepared").GetBool());
line84:
    if (b[0]) goto line87;
    b[0] = static_cast<bool>(j.field("UninstallCleanupBusy").GetBool());
line87:
    if (b[0]) goto line92;
    b[0] = runtime34::SceneCurrent(j,i[0],i[1],i[2]);
    b[0] = !b[0];
line92:
    if (!(b[0])) goto line95;
    return 0;
    goto line95;
line95:
    return 96;
resume96:
    if (b[0]) goto line101;
    return 99;
resume99:
    b[0] = i[3] > 0;
line101:
    if (b[0]) goto line104;
    b[0] = static_cast<bool>(j.field("PPlusSettlementBusy").GetBool());
line104:
    if (b[0]) goto line108;
    b[0] = j.field("PPlusCallbacksPending").GetSInt() > 0;
line108:
    if (b[0]) goto line114;
    i[3] = static_cast<int>(runtime34::Global(j,"PlayerIsSuccubus"));
    b[0] = i[3] == 1;
    b[0] = !b[0];
line114:
    if (!(b[0])) goto line117;
    return 0;
    goto line117;
line117:
    return 118;
resume118:
    return 119;
resume119:
    b[0] = !b[0];
    if (b[0]) goto line126;
    return 123;
resume123:
    return 124;
resume124:
    b[0] = !b[0];
line126:
    if (b[0]) goto line131;
    return 129;
resume129:
    b[0] = !b[0];
line131:
    if (b[0]) goto line137;
    return 135;
resume135:
    b[0] = !b[0];
line137:
    if (!(b[0])) goto line140;
    return 0;
    goto line140;
line140:
    return 148;
resume148:
    b[0] = i[3] == 1;
    b[0] = !b[0];
    if (!(b[0])) goto line153;
    return 0;
    goto line153;
line153:
    b[0] = runtime34::SceneCurrent(j,i[0],i[1],i[2]);
    b[0] = !b[0];
    if (!(b[0])) goto line160;
    return 158;
resume158:
    return 0;
    goto line160;
line160:
    return 161;
resume161:
    b[0] = i[3] > 0;
    if (b[0]) goto line165;
    b[0] = static_cast<bool>(j.field("PPlusSettlementBusy").GetBool());
line165:
    if (b[0]) goto line169;
    b[0] = j.field("PPlusCallbacksPending").GetSInt() > 0;
line169:
    if (b[0]) goto line173;
    b[0] = !j.field("FastMode").GetBool();
line173:
    if (b[0]) goto line177;
    b[0] = !j.field("EnableDrain").GetBool();
line177:
    if (!(b[0])) goto line182;
    return 180;
resume180:
    return 0;
    goto line182;
line182:
    return 183;
resume183:
    return 184;
resume184:
    b[0] = !b[0];
    if (b[0]) goto line190;
    return 188;
resume188:
    b[0] = !b[0];
line190:
    if (b[0]) goto line196;
    return 194;
resume194:
    b[0] = !b[0];
line196:
    if (b[0]) goto line201;
    b[0] = runtime34::SceneCurrent(j,i[0],i[1],i[2]);
    b[0] = !b[0];
line201:
    if (!(b[0])) goto line206;
    return 204;
resume204:
    return 0;
    goto line206;
line206:
    return 210;
resume210:
    i[4] = static_cast<int>(0);
line211:
    b[0] = runtime34::SceneCurrent(j,i[0],i[1],i[2]);
    if (!(b[0])) goto line224;
    return 215;
resume215:
    b[0] = i[3] > 0;
    if (b[0]) goto line219;
    b[0] = static_cast<bool>(j.field("PPlusSettlementBusy").GetBool());
line219:
    if (b[0]) goto line223;
    b[0] = j.field("PPlusCallbacksPending").GetSInt() > 0;
line223:
line224:
    if (!(b[0])) goto line228;
    b[0] = i[4] < 40;
line228:
    if (!(b[0])) goto line233;
    return 230;
resume230:
    i[3] = IntOp(i[4],1,'+');
    i[4] = static_cast<int>(i[3]);
    goto line211;
line233:
    b[0] = runtime34::SceneCurrent(j,i[0],i[1],i[2]);
    b[0] = !b[0];
    if (!(b[0])) goto line242;
    return 238;
resume238:
    return 240;
resume240:
    return 0;
    goto line242;
line242:
    return 243;
resume243:
    b[0] = i[3] > 0;
    if (b[0]) goto line247;
    b[0] = static_cast<bool>(j.field("PPlusSettlementBusy").GetBool());
line247:
    if (b[0]) goto line251;
    b[0] = j.field("PPlusCallbacksPending").GetSInt() > 0;
line251:
    if (b[0]) goto line255;
    b[0] = !j.field("FastMode").GetBool();
line255:
    if (b[0]) goto line259;
    b[0] = !j.field("EnableDrain").GetBool();
line259:
    if (b[0]) goto line262;
    b[0] = static_cast<bool>(j.field("UninstallPrepared").GetBool());
line262:
    if (b[0]) goto line265;
    b[0] = static_cast<bool>(j.field("UninstallCleanupBusy").GetBool());
line265:
    if (!(b[0])) goto line272;
    return 268;
resume268:
    return 270;
resume270:
    return 0;
    goto line272;
line272:
    return 273;
resume273:
    return 274;
resume274:
    b[0] = !b[0];
    if (b[0]) goto line281;
    return 278;
resume278:
    return 279;
resume279:
    b[0] = !b[0];
line281:
    if (b[0]) goto line286;
    return 284;
resume284:
    b[0] = !b[0];
line286:
    if (b[0]) goto line292;
    return 290;
resume290:
    b[0] = !b[0];
line292:
    if (b[0]) goto line297;
    b[0] = runtime34::SceneCurrent(j,i[0],i[1],i[2]);
    b[0] = !b[0];
line297:
    if (!(b[0])) goto line304;
    return 300;
resume300:
    return 302;
resume302:
    return 0;
    goto line304;
line304:
    return 305;
resume305:
    b[0] = i[2] == j.field("PSQSexSceneEpoch").GetSInt();
    if (!(b[0])) goto line310;
    b[0] = i[1] == j.field("FastModeSceneSerial").GetSInt();
line310:
    if (!(b[0])) goto line319;
    return 312;
resume312:
    return 318;
resume318:
    goto line319;
line319:
    return 0;
}

int ReleaseFastModeCallback(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=6 || f.size()!=1 || b.size()!=2) return 0;
    switch(cursor) {
    case 0: break;
    case 10: goto resume10;
    case 14: goto resume14;
    case 24: goto resume24;
    default: return 0;
    }
    b[0] = i[1] == j.field("PSQSexSceneEpoch").GetSInt();
    b[0] = !b[0];
    if (b[0]) goto line7;
    b[0] = i[0] == j.field("FastModeCallbackGeneration").GetSInt();
    b[0] = !b[0];
line7:
    if (!(b[0])) goto line12;
    return 10;
resume10:
    return 0;
    goto line12;
line12:
    return 14;
resume14:
    b[0] = i[1] == j.field("PSQSexSceneEpoch").GetSInt();
    b[0] = !b[0];
    if (b[0]) goto line21;
    b[0] = i[0] == j.field("FastModeCallbackGeneration").GetSInt();
    b[0] = !b[0];
line21:
    if (!(b[0])) goto line25;
    return 24;
resume24:
    goto line25;
line25:
    return 0;
}

int BeginDeferredDrain(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=5 || f.size()!=1 || b.size()!=2) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[2]) return 0;
    switch(cursor) {
    case 0: break;
    case 2: goto resume2;
    case 5: goto resume5;
    case 15: goto resume15;
    case 17: goto resume17;
    case 19: goto resume19;
    case 21: goto resume21;
    case 23: goto resume23;
    case 25: goto resume25;
    case 27: goto resume27;
    default: return 0;
    }
    return 2;
resume2:
    if (b[0]) goto line6;
    return 5;
resume5:
line6:
    if (b[0]) goto line10;
    b[0] = i[0] < 0;
line10:
    if (!(b[0])) goto line13;
    return 0;
    goto line13;
line13:
    return 15;
resume15:
    return 17;
resume17:
    return 19;
resume19:
    return 21;
resume21:
    return 23;
resume23:
    return 25;
resume25:
    return 27;
resume27:
    return 0;
}

int FlushDeferredDrain(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=5 || f.size()!=4 || b.size()!=4) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[2]) return 0;
    if (cursor && j.integer("PSQSexSceneEpoch")!=i[3]) return 0;
    if (j.integer("FastModeCallbackGeneration")!=i[4]) return 0;
    switch(cursor) {
    case 0: break;
    case 2: goto resume2;
    case 10: goto resume10;
    case 18: goto resume18;
    case 25: goto resume25;
    case 28: goto resume28;
    case 31: goto resume31;
    case 35: goto resume35;
    case 39: goto resume39;
    case 41: goto resume41;
    case 43: goto resume43;
    case 45: goto resume45;
    case 47: goto resume47;
    case 49: goto resume49;
    case 64: goto resume64;
    case 65: goto resume65;
    case 67: goto resume67;
    case 72: goto resume72;
    case 78: goto resume78;
    case 92: goto resume92;
    case 96: goto resume96;
    case 101: goto resume101;
    default: return 0;
    }
    return 2;
resume2:
    if (b[0]) goto line6;
    b[0] = i[0] < 0;
line6:
    if (b[0]) goto line13;
    return 10;
resume10:
    b[0] = i[1] == i[0];
    b[0] = !b[0];
line13:
    if (!(b[0])) goto line16;
    return 0;
    goto line16;
line16:
    return 18;
resume18:
    b[0] = i[1] == 1;
    b[0] = !b[0];
    if (!(b[0])) goto line23;
    return 0;
    goto line23;
line23:
    return 25;
resume25:
    f[0] = static_cast<float>(f[1]);
    return 28;
resume28:
    f[2] = static_cast<float>(f[1]);
    return 31;
resume31:
    b[0] = i[1] == 1;
    b[1] = static_cast<bool>(b[0]);
    return 35;
resume35:
    b[0] = i[1] == 1;
    b[2] = static_cast<bool>(b[0]);
    return 39;
resume39:
    return 41;
resume41:
    return 43;
resume43:
    return 45;
resume45:
    return 47;
resume47:
    return 49;
resume49:
    b[0] = f[0] < 0.0f;
    if (!(b[0])) goto line53;
    f[0] = static_cast<float>(0.0f);
    goto line53;
line53:
    b[0] = f[2] < 0.0f;
    if (!(b[0])) goto line57;
    f[2] = static_cast<float>(0.0f);
    goto line57;
line57:
    b[0] = static_cast<bool>(b[1]);
    if (!(b[0])) goto line60;
    b[0] = static_cast<bool>(b[2]);
line60:
    if (!(b[0])) goto line66;
    return 64;
resume64:
    return 65;
resume65:
    goto line66;
line66:
    return 67;
resume67:
    b[0] = i[1] >= 16777231;
    b[0] = !b[0];
    if (b[0]) goto line74;
    return 72;
resume72:
    b[0] = !b[0];
line74:
    if (!(b[0])) goto line98;
    b[0] = !b[1];
    if (!(b[0])) goto line89;
    return 78;
resume78:
    f[1] = f[1] - 1.0f;
    f[3] = static_cast<float>(f[1]);
    b[0] = f[3] < 0.0f;
    if (!(b[0])) goto line84;
    f[3] = static_cast<float>(0.0f);
    goto line84;
line84:
    b[0] = f[0] > f[3];
    if (!(b[0])) goto line88;
    f[0] = static_cast<float>(f[3]);
    goto line88;
line88:
    goto line89;
line89:
    b[0] = f[0] > 0.0f;
    if (!(b[0])) goto line93;
    return 92;
resume92:
    goto line93;
line93:
    b[0] = f[2] > 0.0f;
    if (!(b[0])) goto line97;
    return 96;
resume96:
    goto line97;
line97:
    goto line98;
line98:
    if (!(b[1])) goto line102;
    return 101;
resume101:
    goto line102;
line102:
    return 0;
}

int QueueDeferredDrainDamage(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=4 || f.size()!=3 || b.size()!=4) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[1]) return 0;
    switch(cursor) {
    case 0: break;
    case 2: goto resume2;
    case 10: goto resume10;
    case 16: goto resume16;
    case 24: goto resume24;
    case 27: goto resume27;
    case 28: goto resume28;
    case 32: goto resume32;
    case 36: goto resume36;
    case 37: goto resume37;
    case 40: goto resume40;
    default: return 0;
    }
    return 2;
resume2:
    if (b[2]) goto line6;
    b[2] = f[0] <= 0.0f;
line6:
    if (b[2]) goto line12;
    return 10;
resume10:
    b[2] = i[0] < 0;
line12:
    if (b[2]) goto line19;
    return 16;
resume16:
    b[2] = i[0] == 0;
    b[2] = !b[2];
line19:
    if (!(b[2])) goto line22;
    return 0;
    goto line22;
line22:
    return 24;
resume24:
    f[1] = static_cast<float>(f[2]);
    return 27;
resume27:
    return 28;
resume28:
    b[2] = f[1] >= f[2];
    if (!(b[2])) goto line33;
    return 32;
resume32:
line33:
    if (!(b[2])) goto line42;
    return 36;
resume36:
    return 37;
resume37:
    if (!(b[2])) goto line41;
    return 40;
resume40:
    goto line41;
line41:
    goto line42;
line42:
    return 0;
}

int SuccubusDrain(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=5 || f.size()!=9 || b.size()!=11) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[2]) return 0;
    if (cursor && j.integer("PSQSexSceneEpoch")!=i[3]) return 0;
    if (j.integer("FastModeCallbackGeneration")!=i[4]) return 0;
    switch(cursor) {
    case 0: break;
    case 2: goto resume2;
    case 5: goto resume5;
    case 8: goto resume8;
    case 15: goto resume15;
    case 16: goto resume16;
    case 20: goto resume20;
    case 22: goto resume22;
    case 23: goto resume23;
    case 25: goto resume25;
    case 28: goto resume28;
    case 32: goto resume32;
    case 36: goto resume36;
    case 40: goto resume40;
    case 69: goto resume69;
    case 71: goto resume71;
    case 75: goto resume75;
    case 76: goto resume76;
    case 77: goto resume77;
    case 80: goto resume80;
    case 83: goto resume83;
    case 87: goto resume87;
    case 100: goto resume100;
    case 104: goto resume104;
    case 111: goto resume111;
    case 112: goto resume112;
    case 115: goto resume115;
    case 117: goto resume117;
    case 120: goto resume120;
    case 122: goto resume122;
    case 124: goto resume124;
    case 126: goto resume126;
    case 129: goto resume129;
    case 130: goto resume130;
    case 132: goto resume132;
    case 135: goto resume135;
    case 140: goto resume140;
    case 145: goto resume145;
    case 158: goto resume158;
    case 161: goto resume161;
    case 165: goto resume165;
    case 169: goto resume169;
    case 172: goto resume172;
    case 183: goto resume183;
    case 184: goto resume184;
    case 185: goto resume185;
    case 190: goto resume190;
    case 192: goto resume192;
    case 195: goto resume195;
    case 199: goto resume199;
    case 202: goto resume202;
    case 203: goto resume203;
    case 204: goto resume204;
    case 206: goto resume206;
    case 207: goto resume207;
    case 208: goto resume208;
    case 210: goto resume210;
    case 214: goto resume214;
    case 216: goto resume216;
    case 219: goto resume219;
    case 224: goto resume224;
    case 226: goto resume226;
    case 229: goto resume229;
    case 231: goto resume231;
    case 234: goto resume234;
    default: return 0;
    }
    if (!(j.field("EnableDrain").GetBool())) goto line236;
    return 2;
resume2:
    f[1] = static_cast<float>(f[2]);
    if (!(j.field("UseArousalAtDrain").GetBool())) goto line7;
    return 5;
resume5:
    f[0] = static_cast<float>(f[2]);
    goto line7;
line7:
    return 8;
resume8:
    b[8] = i[0] == 4;
    if (!(b[8])) goto line13;
    f[2] = f[0] * j.field("LoversDrainMult").GetFloat();
    f[0] = static_cast<float>(f[2]);
    goto line13;
line13:
    f[3] = static_cast<float>(f[0]);
    return 15;
resume15:
    return 16;
resume16:
    b[8] = i[0] >= 16777231;
    if (!(b[8])) goto line24;
    return 20;
resume20:
    f[4] = runtime34::Global(j,"SuccubusRank");
    return 22;
resume22:
    return 23;
resume23:
    goto line24;
line24:
    return 25;
resume25:
    if (!(b[8])) goto line30;
    return 28;
resume28:
    b[8] = i[0] == 2;
line30:
    if (!(b[8])) goto line34;
    return 32;
resume32:
    f[3] = static_cast<float>(f[4]);
    goto line42;
line34:
    return 36;
resume36:
    b[8] = f[3] > f[4];
    if (!(b[8])) goto line42;
    return 40;
resume40:
    f[3] = static_cast<float>(f[4]);
    goto line42;
line42:
    b[8] = static_cast<bool>(b[5]);
    if (!(b[8])) goto line45;
    b[8] = static_cast<bool>(b[6]);
line45:
    if (!(b[8])) goto line48;
    b[8] = static_cast<bool>(b[7]);
line48:
    if (!(b[8])) goto line52;
    f[4] = j.field("CumInflationValue").GetFloat() + f[3];
    j.field("CumInflationValue").SetFloat(static_cast<float>(f[4]));
    goto line52;
line52:
    b[8] = !j.field("ManualDigestionMode").GetBool();
    if (b[8]) goto line57;
    b[8] = !b[5];
line57:
    if (b[8]) goto line61;
    b[8] = !b[6];
line61:
    if (b[8]) goto line65;
    b[8] = !b[7];
line65:
    if (!(b[8])) goto line72;
    return 69;
resume69:
    f[4] = f[4] - f[3];
    return 71;
resume71:
    goto line72;
line72:
    b[8] = f[3] > 0.0f;
    if (!(b[8])) goto line78;
    return 75;
resume75:
    return 76;
resume76:
    return 77;
resume77:
    goto line78;
line78:
    f[5] = static_cast<float>(0.0f);
    return 80;
resume80:
    if (!(b[8])) goto line85;
    return 83;
resume83:
    b[8] = i[0] == 2;
line85:
    if (!(b[8])) goto line89;
    return 87;
resume87:
    f[5] = static_cast<float>(f[4]);
    goto line98;
line89:
    f[4] = runtime34::Global(j,"SuccubusRank");
    b[8] = f[4] > 0.0f;
    if (!(b[8])) goto line98;
    f[4] = runtime34::Global(j,"SuccubusRank");
    f[4] = f[4] * 100.0f;
    f[4] = f[3] / f[4];
    f[4] = f[4] * f[1];
    f[5] = static_cast<float>(f[4]);
    goto line98;
line98:
    return 100;
resume100:
    f[6] = static_cast<float>(f[4]);
    return 104;
resume104:
    f[4] = runtime34::Global(j,"SuccubusRank");
    return 111;
resume111:
    return 112;
resume112:
    b[8] = !b[8];
    if (!(b[8])) goto line123;
    return 115;
resume115:
    return 117;
resume117:
    f[7] = static_cast<float>(f[4]);
    return 120;
resume120:
    f[4] = f[7] + 1.0f;
    return 122;
resume122:
    goto line123;
line123:
    return 124;
resume124:
    b[9] = static_cast<bool>(b[8]);
    return 126;
resume126:
    b[8] = i[0] >= 16777232;
    if (!(b[8])) goto line131;
    return 129;
resume129:
    return 130;
resume130:
    goto line131;
line131:
    return 132;
resume132:
    if (!(b[8])) goto line137;
    return 135;
resume135:
    b[8] = i[0] == 4;
line137:
    if (!(b[8])) goto line142;
    return 140;
resume140:
    b[8] = f[4] > 0.0f;
line142:
    if (b[8]) goto line156;
    return 145;
resume145:
    if (!(b[8])) goto line148;
    b[8] = static_cast<bool>(b[9]);
line148:
    if (!(b[8])) goto line152;
    b[8] = f[3] >= 50.0f;
line152:
    if (!(b[8])) goto line155;
    b[8] = static_cast<bool>(b[2]);
line155:
line156:
    if (!(b[8])) goto line191;
    return 158;
resume158:
    if (!(b[8])) goto line163;
    return 161;
resume161:
    b[8] = i[0] == 4;
line163:
    if (!(b[8])) goto line168;
    return 165;
resume165:
    i[0] = static_cast<int>(f[4]);
    i[1] = static_cast<int>(i[0]);
    goto line181;
line168:
    return 169;
resume169:
    b[8] = i[0] >= 16777231;
    if (!(b[8])) goto line174;
    return 172;
resume172:
    i[1] = static_cast<int>(i[0]);
    goto line181;
line174:
    b[8] = f[3] >= 50.0f;
    if (!(b[8])) goto line181;
    i[0] = IntOp(i[1],1,'+');
    i[1] = static_cast<int>(i[0]);
    f[4] = f[3] - 50.0f;
    f[3] = static_cast<float>(f[4]);
    goto line174;
line181:
    return 183;
resume183:
    return 184;
resume184:
    return 185;
resume185:
    return 190;
resume190:
    goto line235;
line191:
    return 192;
resume192:
    if (!(b[8])) goto line197;
    return 195;
resume195:
    b[8] = i[0] == 4;
line197:
    if (!(b[8])) goto line201;
    return 199;
resume199:
    f[3] = static_cast<float>(f[4]);
    goto line201;
line201:
    return 202;
resume202:
    return 203;
resume203:
    return 204;
resume204:
    f[8] = static_cast<float>(f[4]);
    return 206;
resume206:
    return 207;
resume207:
    return 208;
resume208:
    return 210;
resume210:
    i[0] = static_cast<int>(f[3]);
    return 214;
resume214:
    if (!(b[4])) goto line235;
    return 216;
resume216:
    if (!(b[8])) goto line221;
    return 219;
resume219:
    b[8] = i[0] == 4;
line221:
    if (!(b[8])) goto line227;
    return 224;
resume224:
    return 226;
resume226:
    goto line231;
line227:
    f[4] = f[3] / 10.0f;
    return 229;
resume229:
    f[4] = f[3] / 15.0f;
    return 231;
resume231:
line231:
    return 234;
resume234:
    goto line235;
line235:
    goto line236;
line236:
    return 0;
}

int SuccubusLevelUp(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=6 || f.size()!=7 || b.size()!=3) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[3]) return 0;
    switch(cursor) {
    case 0: break;
    case 8: goto resume8;
    case 13: goto resume13;
    case 15: goto resume15;
    case 20: goto resume20;
    case 26: goto resume26;
    case 31: goto resume31;
    case 38: goto resume38;
    case 45: goto resume45;
    case 49: goto resume49;
    case 52: goto resume52;
    case 57: goto resume57;
    case 63: goto resume63;
    case 67: goto resume67;
    case 73: goto resume73;
    case 76: goto resume76;
    case 79: goto resume79;
    case 91: goto resume91;
    case 92: goto resume92;
    case 93: goto resume93;
    case 95: goto resume95;
    case 98: goto resume98;
    case 101: goto resume101;
    case 104: goto resume104;
    case 106: goto resume106;
    case 120: goto resume120;
    case 121: goto resume121;
    case 122: goto resume122;
    case 124: goto resume124;
    case 127: goto resume127;
    case 130: goto resume130;
    case 133: goto resume133;
    case 148: goto resume148;
    case 149: goto resume149;
    case 150: goto resume150;
    case 152: goto resume152;
    case 155: goto resume155;
    case 158: goto resume158;
    case 160: goto resume160;
    case 162: goto resume162;
    case 177: goto resume177;
    case 178: goto resume178;
    case 179: goto resume179;
    case 181: goto resume181;
    case 184: goto resume184;
    case 187: goto resume187;
    case 190: goto resume190;
    case 205: goto resume205;
    case 206: goto resume206;
    case 207: goto resume207;
    case 209: goto resume209;
    case 212: goto resume212;
    case 215: goto resume215;
    case 218: goto resume218;
    case 233: goto resume233;
    case 234: goto resume234;
    case 235: goto resume235;
    case 237: goto resume237;
    case 240: goto resume240;
    case 243: goto resume243;
    case 246: goto resume246;
    case 261: goto resume261;
    case 262: goto resume262;
    case 263: goto resume263;
    case 265: goto resume265;
    case 268: goto resume268;
    case 271: goto resume271;
    case 274: goto resume274;
    case 282: goto resume282;
    case 285: goto resume285;
    case 287: goto resume287;
    case 289: goto resume289;
    case 290: goto resume290;
    case 291: goto resume291;
    default: return 0;
    }
    i[1] = static_cast<int>(runtime34::Global(j,"SuccubusRank"));
    i[0] = static_cast<int>(i[1]);
    f[2] = f[0] * j.field("EXPGainedMultipliers").GetFloat();
    f[1] = static_cast<float>(f[2]);
    b[0] = f[1] == 0.0f;
    b[0] = !b[0];
    if (!(b[0])) goto line14;
    return 8;
resume8:
    f[2] = runtime34::Global(j,"SuccubusEXP");
    f[2] = f[2] * 100.0f;
    return 13;
resume13:
    goto line14;
line14:
    return 15;
resume15:
    f[2] = runtime34::Global(j,"SuccubusRank");
    f[3] = static_cast<float>(f[2]);
    f[2] = runtime34::Global(j,"SuccubusEXP");
    f[2] = f[2] / 6.0f;
    return 20;
resume20:
    f[4] = static_cast<float>(f[2]);
    f[2] = 6.0f * f[3];
    f[2] = f[2] + f[4];
    f[2] = f[2] * j.field("FortifyDestructionMult").GetFloat();
    f[2] = 20.0f + f[2];
    return 26;
resume26:
    f[2] = 6.0f * f[3];
    f[2] = f[2] + f[4];
    f[2] = f[2] * j.field("FortifyIllusionMult").GetFloat();
    f[2] = 20.0f + f[2];
    return 31;
resume31:
    f[2] = 2.0f * f[3];
    f[5] = 0.5f * f[4];
    f[5] = f[2] + f[5];
    f[5] = f[5] + 6.0f;
    f[5] = f[5] * j.field("MagicResistanceMult").GetFloat();
    f[5] = 10.0f + f[5];
    return 38;
resume38:
    f[5] = 6.0f * f[3];
    f[5] = f[5] + f[4];
    f[5] = f[5] / 100.0f;
    f[5] = f[5] * j.field("FortifyIllusionMult").GetFloat();
    f[5] = 1.0f + f[5];
    f[6] = static_cast<float>(f[5]);
    return 45;
resume45:
    b[0] = f[5] == f[6];
    b[0] = !b[0];
    if (!(b[0])) goto line50;
    return 49;
resume49:
    goto line50;
line50:
    return 52;
resume52:
    if (!(b[0])) goto line58;
    f[5] = 6.0f * f[3];
    f[5] = 20.0f + f[5];
    f[5] = f[5] + f[4];
    return 57;
resume57:
    goto line58;
line58:
    f[5] = j.field("MaxEnergy").GetFloat() * j.field("EnergyConsumptionPerMax").GetFloat();
    f[5] = f[5] / 100.0f;
    j.field("EnergyConsumption").SetFloat(static_cast<float>(f[5]));
    i[2] = static_cast<int>(0);
    return 63;
resume63:
    b[0] = i[1] >= 16777234;
    if (!(b[0])) goto line69;
    return 67;
resume67:
    i[2] = static_cast<int>(i[1]);
    goto line69;
line69:
    b[0] = i[2] > 0;
    if (!(b[0])) goto line80;
    f[5] = static_cast<float>(i[2]);
    return 73;
resume73:
    return 76;
resume76:
    return 79;
resume79:
    goto line281;
line80:
    b[0] = i[2] == 0;
    if (!(b[0])) goto line281;
    f[5] = runtime34::Global(j,"SuccubusRank");
    b[0] = f[5] == 1.0f;
    if (!(b[0])) goto line89;
    f[5] = runtime34::Global(j,"SuccubusEXP");
    b[0] = f[5] >= 10.0f;
line89:
    if (!(b[0])) goto line111;
    return 91;
resume91:
    return 92;
resume92:
    return 93;
resume93:
    if (!(j.field("EnableSuccubusDrainFF").GetBool())) goto line96;
    return 95;
resume95:
    goto line96;
line96:
    if (!(j.field("EnableSuccubusDrainHealthSpell").GetBool())) goto line99;
    return 98;
resume98:
    goto line99;
line99:
    if (!(j.field("EnableSuccubusDrainStaminaSpell").GetBool())) goto line102;
    return 101;
resume101:
    goto line102;
line102:
    if (!(j.field("EnableFortifyBartar").GetBool())) goto line105;
    return 104;
resume104:
    goto line105;
line105:
    return 106;
resume106:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainStaminaSpell01"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainHealthSpell01"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainFF01"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyBartarSpell1"));
    goto line280;
line111:
    f[5] = runtime34::Global(j,"SuccubusRank");
    b[0] = f[5] == 2.0f;
    if (!(b[0])) goto line118;
    f[5] = runtime34::Global(j,"SuccubusEXP");
    b[0] = f[5] >= 50.0f;
line118:
    if (!(b[0])) goto line139;
    return 120;
resume120:
    return 121;
resume121:
    return 122;
resume122:
    if (!(j.field("EnableSuccubusDrainStaminaSpell").GetBool())) goto line125;
    return 124;
resume124:
    goto line125;
line125:
    if (!(j.field("EnableSuccubusDrainHealthSpell").GetBool())) goto line128;
    return 127;
resume127:
    goto line128;
line128:
    if (!(j.field("EnableSuccubusDrainFF").GetBool())) goto line131;
    return 130;
resume130:
    goto line131;
line131:
    if (!(j.field("EnableFortifyBartar").GetBool())) goto line134;
    return 133;
resume133:
    goto line134;
line134:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainStaminaSpell02"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainHealthSpell02"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainFF02"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyBartarSpell2"));
    goto line280;
line139:
    f[5] = runtime34::Global(j,"SuccubusRank");
    b[0] = f[5] == 3.0f;
    if (!(b[0])) goto line146;
    f[5] = runtime34::Global(j,"SuccubusEXP");
    b[0] = f[5] >= 100.0f;
line146:
    if (!(b[0])) goto line168;
    return 148;
resume148:
    return 149;
resume149:
    return 150;
resume150:
    if (!(j.field("EnableSuccubusDrainStaminaSpell").GetBool())) goto line153;
    return 152;
resume152:
    goto line153;
line153:
    if (!(j.field("EnableSuccubusDrainHealthSpell").GetBool())) goto line156;
    return 155;
resume155:
    goto line156;
line156:
    if (!(j.field("EnableSuccubusDrainFF").GetBool())) goto line159;
    return 158;
resume158:
    goto line159;
line159:
    return 160;
resume160:
    if (!(j.field("EnableFortifyBartar").GetBool())) goto line163;
    return 162;
resume162:
    goto line163;
line163:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainStaminaSpell03"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainHealthSpell03"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainFF03"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyBartarSpell3"));
    goto line280;
line168:
    f[5] = runtime34::Global(j,"SuccubusRank");
    b[0] = f[5] == 4.0f;
    if (!(b[0])) goto line175;
    f[5] = runtime34::Global(j,"SuccubusEXP");
    b[0] = f[5] >= 250.0f;
line175:
    if (!(b[0])) goto line196;
    return 177;
resume177:
    return 178;
resume178:
    return 179;
resume179:
    if (!(j.field("EnableSuccubusDrainStaminaSpell").GetBool())) goto line182;
    return 181;
resume181:
    goto line182;
line182:
    if (!(j.field("EnableSuccubusDrainHealthSpell").GetBool())) goto line185;
    return 184;
resume184:
    goto line185;
line185:
    if (!(j.field("EnableSuccubusDrainFF").GetBool())) goto line188;
    return 187;
resume187:
    goto line188;
line188:
    if (!(j.field("EnableFortifyBartar").GetBool())) goto line191;
    return 190;
resume190:
    goto line191;
line191:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainStaminaSpell04"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainHealthSpell04"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainFF04"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyBartarSpell4"));
    goto line280;
line196:
    f[5] = runtime34::Global(j,"SuccubusRank");
    b[0] = f[5] == 5.0f;
    if (!(b[0])) goto line203;
    f[5] = runtime34::Global(j,"SuccubusEXP");
    b[0] = f[5] >= 500.0f;
line203:
    if (!(b[0])) goto line224;
    return 205;
resume205:
    return 206;
resume206:
    return 207;
resume207:
    if (!(j.field("EnableSuccubusDrainStaminaSpell").GetBool())) goto line210;
    return 209;
resume209:
    goto line210;
line210:
    if (!(j.field("EnableSuccubusDrainHealthSpell").GetBool())) goto line213;
    return 212;
resume212:
    goto line213;
line213:
    if (!(j.field("EnableSuccubusDrainFF").GetBool())) goto line216;
    return 215;
resume215:
    goto line216;
line216:
    if (!(j.field("EnableFortifyBartar").GetBool())) goto line219;
    return 218;
resume218:
    goto line219;
line219:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainStaminaSpell05"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainHealthSpell05"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainFF05"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyBartarSpell5"));
    goto line280;
line224:
    f[5] = runtime34::Global(j,"SuccubusRank");
    b[0] = f[5] == 6.0f;
    if (!(b[0])) goto line231;
    f[5] = runtime34::Global(j,"SuccubusEXP");
    b[0] = f[5] >= 1000.0f;
line231:
    if (!(b[0])) goto line252;
    return 233;
resume233:
    return 234;
resume234:
    return 235;
resume235:
    if (!(j.field("EnableSuccubusDrainStaminaSpell").GetBool())) goto line238;
    return 237;
resume237:
    goto line238;
line238:
    if (!(j.field("EnableSuccubusDrainHealthSpell").GetBool())) goto line241;
    return 240;
resume240:
    goto line241;
line241:
    if (!(j.field("EnableSuccubusDrainFF").GetBool())) goto line244;
    return 243;
resume243:
    goto line244;
line244:
    if (!(j.field("EnableFortifyBartar").GetBool())) goto line247;
    return 246;
resume246:
    goto line247;
line247:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainStaminaSpell06"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainHealthSpell06"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainFF06"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyBartarSpell6"));
    goto line280;
line252:
    f[5] = runtime34::Global(j,"SuccubusRank");
    b[0] = f[5] == 7.0f;
    if (!(b[0])) goto line259;
    f[5] = runtime34::Global(j,"SuccubusEXP");
    b[0] = f[5] >= 2000.0f;
line259:
    if (!(b[0])) goto line280;
    return 261;
resume261:
    return 262;
resume262:
    return 263;
resume263:
    if (!(j.field("EnableSuccubusDrainStaminaSpell").GetBool())) goto line266;
    return 265;
resume265:
    goto line266;
line266:
    if (!(j.field("EnableSuccubusDrainHealthSpell").GetBool())) goto line269;
    return 268;
resume268:
    goto line269;
line269:
    if (!(j.field("EnableSuccubusDrainFF").GetBool())) goto line272;
    return 271;
resume271:
    goto line272;
line272:
    if (!(j.field("EnableFortifyBartar").GetBool())) goto line275;
    return 274;
resume274:
    goto line275;
line275:
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainStaminaSpell07"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainHealthSpell07"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("SuccubusDrainFF07"));
    b[0] = Remove(j,j.prop<RE::SpellItem>("FortifyBartarSpell7"));
    goto line280;
line280:
    goto line281;
line281:
    return 282;
resume282:
    b[1] = static_cast<bool>(b[0]);
    i[1] = static_cast<int>(runtime34::Global(j,"SuccubusRank"));
    return 285;
resume285:
    if (!(b[1])) goto line288;
    return 287;
resume287:
    goto line289;
line288:
    return 289;
resume289:
line289:
    return 290;
resume290:
    return 291;
resume291:
    return 0;
}

int ProcessingArousal(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=4 || f.size()!=5 || b.size()!=2) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[1]) return 0;
    switch(cursor) {
    case 0: break;
    case 2: goto resume2;
    case 5: goto resume5;
    case 8: goto resume8;
    default: return 0;
    }
    return 2;
resume2:
    f[2] = static_cast<float>(i[0]);
    f[1] = static_cast<float>(f[2]);
    return 5;
resume5:
    b[0] = i[0] >= 16777232;
    if (!(b[0])) goto line10;
    return 8;
resume8:
    f[4] = f[2]; return 0;
    goto line10;
line10:
    b[0] = f[1] < 0.0f;
    if (!(b[0])) goto line14;
    f[4] = f[0]; return 0;
    goto line14;
line14:
    f[2] = f[1] * f[1];
    f[2] = f[2] / 10000.0f;
    f[3] = static_cast<float>(f[2]);
    b[0] = f[3] < 0.10000000149011612f;
    if (!(b[0])) goto line22;
    f[2] = f[0] * 0.10000000149011612f;
    f[4] = f[2]; return 0;
    goto line24;
line22:
    f[2] = f[0] * f[3];
    f[4] = f[2]; return 0;
line24:
    return 0;
}

int ResetStatPoolEditsOnLoad(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=4 || f.size()!=1 || b.size()!=3) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[1]) return 0;
    switch(cursor) {
    case 0: break;
    case 1: goto resume1;
    case 3: goto resume3;
    case 26: goto resume26;
    case 47: goto resume47;
    default: return 0;
    }
    return 1;
resume1:
    j.field("PrimedTransformPoolLoad").SetSInt(static_cast<int>(-1));
    return 3;
resume3:
    j.field("TransformRefillBusyOwner").SetSInt(static_cast<int>(-1));
    b[1] = static_cast<bool>(j.field("StatPoolEditBusy").GetBool());
    if (b[1]) goto line7;
    b[1] = static_cast<bool>(j.field("SatiationRefreshBusy").GetBool());
line7:
    if (b[1]) goto line10;
    b[1] = static_cast<bool>(j.field("ContinuousSyncBusy").GetBool());
line10:
    b[0] = static_cast<bool>(b[1]);
    b[1] = !j.field("StatCachesMigrated").GetBool();
    if (!(b[1])) goto line28;
    j.field("StatCachesMigrated").SetBool(static_cast<bool>(true));
    b[1] = !b[0];
    if (!(b[1])) goto line27;
    j.field("StableAppliedContinuousMode").SetSInt(static_cast<int>(j.field("AppliedContinuousMode").GetSInt()));
    j.field("StableAppliedContinuousRank").SetSInt(static_cast<int>(j.field("AppliedContinuousRank").GetSInt()));
    j.field("StableAppliedContinuousHealth").SetFloat(static_cast<float>(j.field("AppliedContinuousHealth").GetFloat()));
    j.field("StableAppliedContinuousMagicka").SetFloat(static_cast<float>(j.field("AppliedContinuousMagicka").GetFloat()));
    j.field("StableAppliedContinuousStamina").SetFloat(static_cast<float>(j.field("AppliedContinuousStamina").GetFloat()));
    j.field("StableAppliedContinuousCarry").SetFloat(static_cast<float>(j.field("AppliedContinuousCarry").GetFloat()));
    j.field("StableAppliedContinuousUnarmed").SetFloat(static_cast<float>(j.field("AppliedContinuousUnarmed").GetFloat()));
    return 26;
resume26:
    goto line27;
line27:
    goto line28;
line28:
    i[0] = IntOp(j.field("StatPoolEditEpoch").GetSInt(),1,'+');
    j.field("StatPoolEditEpoch").SetSInt(static_cast<int>(i[0]));
    j.field("StatPoolEditBusy").SetBool(static_cast<bool>(false));
    j.field("SatiationRefreshBusy").SetBool(static_cast<bool>(false));
    j.field("ContinuousSyncBusy").SetBool(static_cast<bool>(false));
    j.field("SatiationRefreshPending").SetBool(static_cast<bool>(true));
    j.field("TransformBuffRefreshPending").SetBool(static_cast<bool>(true));
    j.field("ContinuousRecordSyncPending").SetBool(static_cast<bool>(true));
    j.field("TransformRecordSyncPending").SetBool(static_cast<bool>(true));
    j.field("SatiationRecordSyncPending").SetBool(static_cast<bool>(true));
    if (!(b[0])) goto line48;
    j.field("ContinuousSyncPending").SetBool(static_cast<bool>(true));
    j.field("ForceTransformBuffRefresh").SetBool(static_cast<bool>(true));
    j.field("StableAppliedContinuousMode").SetSInt(static_cast<int>(-1));
    return 47;
resume47:
    goto line48;
line48:
    return 0;
}

int CancelInterruptedAppearanceOnLoad(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=7 || f.size()!=1 || b.size()!=2) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[4]) return 0;
    switch(cursor) {
    case 0: break;
    case 6: goto resume6;
    case 9: goto resume9;
    case 45: goto resume45;
    case 46: goto resume46;
    case 63: goto resume63;
    case 68: goto resume68;
    case 71: goto resume71;
    default: return 0;
    }
    i[0] = IntOp(j.field("AppearanceOperationId").GetSInt(),1,'+');
    j.field("AppearanceOperationId").SetSInt(static_cast<int>(i[0]));
    i[1] = static_cast<int>(j.field("AppearanceOperationId").GetSInt());
    i[2] = static_cast<int>(j.field("PSQLoadEpoch").GetSInt());
    i[3] = static_cast<int>(0);
    return 6;
resume6:
    b[0] = i[0] >= 16777227;
    if (!(b[0])) goto line11;
    return 9;
resume9:
    i[3] = static_cast<int>(i[0]);
    goto line30;
line11:
    b[0] = static_cast<bool>(j.field("AppearanceRecoveryPending").GetBool());
    if (b[0]) goto line14;
    b[0] = static_cast<bool>(j.field("IsHenshinchu").GetBool());
line14:
    if (!(b[0])) goto line17;
    i[3] = static_cast<int>(2);
    goto line30;
line17:
    b[0] = j.field("AppearanceTransformDirection").GetSInt() == 1;
    if (!(b[0])) goto line22;
    b[0] = !j.field("IsHenshined").GetBool();
line22:
    if (!(b[0])) goto line25;
    i[3] = static_cast<int>(1);
    goto line30;
line25:
    b[0] = j.field("AppearanceTransformDirection").GetSInt() == 0;
    b[0] = !b[0];
    if (!(b[0])) goto line30;
    i[3] = static_cast<int>(2);
    goto line30;
line30:
    b[0] = i[1] == j.field("AppearanceOperationId").GetSInt();
    b[0] = !b[0];
    if (b[0]) goto line37;
    b[0] = i[2] == j.field("PSQLoadEpoch").GetSInt();
    b[0] = !b[0];
line37:
    if (!(b[0])) goto line40;
    return 0;
    goto line40;
line40:
    b[0] = i[3] == 2;
    if (!(b[0])) goto line44;
    j.field("AppearanceRecoveryPending").SetBool(static_cast<bool>(true));
    goto line44;
line44:
    return 45;
resume45:
    return 46;
resume46:
    f[0] = f[0] + 3.0f;
    j.field("AppearanceRecoveryAfter").SetFloat(static_cast<float>(f[0]));
    j.field("AppearanceEditBusy").SetBool(static_cast<bool>(false));
    j.field("IsHenshinchu").SetBool(static_cast<bool>(false));
    j.field("BodySelectionRefreshBusy").SetBool(static_cast<bool>(false));
    j.field("AppearanceTransformDirection").SetSInt(static_cast<int>(0));
    j.field("AppearanceRecoveryInProgress").SetBool(static_cast<bool>(false));
    j.field("AppearanceRecoveryRequested").SetBool(static_cast<bool>(false));
    b[0] = i[3] == 1;
    if (!(b[0])) goto line59;
    b[0] = !j.field("AppearanceRecoveryPending").GetBool();
line59:
    if (!(b[0])) goto line65;
    return 63;
resume63:
    b[0] = !b[0];
line65:
    if (!(b[0])) goto line69;
    return 68;
resume68:
    goto line69;
line69:
    return 71;
resume71:
    return 0;
}

int InvalidateAppearanceForLoad(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=4 || f.size()!=1 || b.size()!=2) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[1]) return 0;
    switch(cursor) {
    case 0: break;
    case 11: goto resume11;
    default: return 0;
    }
    b[0] = i[0] == j.field("PSQLoadEpoch").GetSInt();
    b[0] = !b[0];
    if (b[0]) goto line6;
    b[0] = j.field("AppearanceInvalidatedLoad").GetSInt() == i[0];
line6:
    if (!(b[0])) goto line9;
    return 0;
    goto line9;
line9:
    j.field("AppearanceInvalidatedLoad").SetSInt(static_cast<int>(i[0]));
    return 11;
resume11:
    return 0;
}

int RestoreRetirementPools(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=4 || f.size()!=3 || b.size()!=3) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[1]) return 0;
    switch(cursor) {
    case 0: break;
    case 15: goto resume15;
    case 19: goto resume19;
    case 33: goto resume33;
    case 39: goto resume39;
    case 45: goto resume45;
    default: return 0;
    }
    b[1] = i[0] < 0;
    if (!(b[1])) goto line5;
    i[0] = static_cast<int>(j.field("AppearanceOperationId").GetSInt());
    b[0] = static_cast<bool>(j.field("AppearanceEditBusy").GetBool());
    goto line5;
line5:
    b[1] = runtime34::OwnerCurrent(j,i[0],b[0]);
    b[1] = !b[1];
    if (!(b[1])) goto line10;
    return 0;
    goto line10;
line10:
    b[1] = !j.field("RetirementPoolsPending").GetBool();
    if (b[1]) goto line16;
    return 15;
resume15:
line16:
    if (b[1]) goto line20;
    return 19;
resume19:
line20:
    if (!(b[1])) goto line23;
    return 0;
    goto line23;
line23:
    f[0] = static_cast<float>(j.field("RetirementSavedHealth").GetFloat());
    f[1] = static_cast<float>(j.field("RetirementSavedMagicka").GetFloat());
    f[2] = static_cast<float>(j.field("RetirementSavedStamina").GetFloat());
    b[1] = runtime34::OwnerCurrent(j,i[0],b[0]);
    b[1] = !b[1];
    if (!(b[1])) goto line31;
    return 0;
    goto line31;
line31:
    j.field("RetirementPoolsPending").SetBool(static_cast<bool>(false));
    return 33;
resume33:
    b[1] = runtime34::OwnerCurrent(j,i[0],b[0]);
    b[1] = !b[1];
    if (!(b[1])) goto line38;
    return 0;
    goto line38;
line38:
    return 39;
resume39:
    b[1] = runtime34::OwnerCurrent(j,i[0],b[0]);
    b[1] = !b[1];
    if (!(b[1])) goto line44;
    return 0;
    goto line44;
line44:
    return 45;
resume45:
    return 0;
}

int ClearContinuousRankEffects(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=6 || f.size()!=1 || b.size()!=3) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[3]) return 0;
    switch(cursor) {
    case 0: break;
    case 12: goto resume12;
    case 18: goto resume18;
    case 25: goto resume25;
    case 27: goto resume27;
    default: return 0;
    }
    b[1] = i[1] < 0;
    b[0] = static_cast<bool>(b[1]);
    b[1] = i[0] < 0;
    if (!(b[1])) goto line10;
    if (!(j.field("AppearanceEditBusy").GetBool())) goto line8;
    j.field("ContinuousSyncPending").SetBool(static_cast<bool>(true));
    return 0;
    goto line8;
line8:
    i[0] = static_cast<int>(j.field("AppearanceOperationId").GetSInt());
    goto line10;
line10:
    if (!(b[0])) goto line14;
    return 12;
resume12:
    i[1] = static_cast<int>(i[2]);
    goto line14;
line14:
    b[1] = i[1] < 0;
    if (b[1]) goto line20;
    return 18;
resume18:
    b[1] = !b[1];
line20:
    if (!(b[1])) goto line24;
    j.field("ContinuousSyncPending").SetBool(static_cast<bool>(true));
    return 0;
    goto line24;
line24:
    return 25;
resume25:
    if (!(b[0])) goto line28;
    return 27;
resume27:
    goto line28;
line28:
    return 0;
}

int ClearContinuousRankEffectsCore(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=5 || f.size()!=4 || b.size()!=2) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[2]) return 0;
    switch(cursor) {
    case 0: break;
    case 1: goto resume1;
    case 6: goto resume6;
    case 10: goto resume10;
    case 12: goto resume12;
    case 16: goto resume16;
    case 19: goto resume19;
    case 21: goto resume21;
    case 23: goto resume23;
    case 25: goto resume25;
    case 30: goto resume30;
    case 31: goto resume31;
    case 36: goto resume36;
    case 37: goto resume37;
    case 42: goto resume42;
    case 46: goto resume46;
    case 50: goto resume50;
    case 55: goto resume55;
    case 57: goto resume57;
    case 62: goto resume62;
    case 63: goto resume63;
    case 68: goto resume68;
    case 70: goto resume70;
    case 75: goto resume75;
    case 76: goto resume76;
    case 77: goto resume77;
    default: return 0;
    }
    return 1;
resume1:
    b[0] = !b[0];
    if (!(b[0])) goto line5;
    return 0;
    goto line5;
line5:
    return 6;
resume6:
    if (!(b[0])) goto line9;
    return 0;
    goto line9;
line9:
    return 10;
resume10:
    return 12;
resume12:
    if (!(b[0])) goto line17;
    return 16;
resume16:
line17:
    if (!(b[0])) goto line69;
    return 19;
resume19:
    f[0] = static_cast<float>(f[1]);
    return 21;
resume21:
    f[2] = static_cast<float>(f[1]);
    return 23;
resume23:
    f[3] = static_cast<float>(f[1]);
    return 25;
resume25:
    b[0] = !b[0];
    if (!(b[0])) goto line29;
    return 0;
    goto line29;
line29:
    return 30;
resume30:
    return 31;
resume31:
    b[0] = !b[0];
    if (!(b[0])) goto line35;
    return 0;
    goto line35;
line35:
    return 36;
resume36:
    return 37;
resume37:
    b[0] = !b[0];
    if (!(b[0])) goto line41;
    return 0;
    goto line41;
line41:
    return 42;
resume42:
    b[0] = f[0] > 0.0f;
    if (!(b[0])) goto line48;
    return 46;
resume46:
    b[0] = !b[0];
line48:
    if (!(b[0])) goto line56;
    return 50;
resume50:
    b[0] = !b[0];
    if (!(b[0])) goto line54;
    return 0;
    goto line54;
line54:
    return 55;
resume55:
    goto line56;
line56:
    return 57;
resume57:
    b[0] = !b[0];
    if (!(b[0])) goto line61;
    return 0;
    goto line61;
line61:
    return 62;
resume62:
    return 63;
resume63:
    b[0] = !b[0];
    if (!(b[0])) goto line67;
    return 0;
    goto line67;
line67:
    return 68;
resume68:
    goto line69;
line69:
    return 70;
resume70:
    b[0] = !b[0];
    if (!(b[0])) goto line74;
    return 0;
    goto line74;
line74:
    return 75;
resume75:
    return 76;
resume76:
    return 77;
resume77:
    b[0] = !b[0];
    if (!(b[0])) goto line81;
    return 0;
    goto line81;
line81:
    j.field("StableAppliedContinuousMode").SetSInt(static_cast<int>(-1));
    return 0;
}

int CleanupRetiredFastModeKeys(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=6 || f.size()!=1 || b.size()!=3) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[3]) return 0;
    switch(cursor) {
    case 0: break;
    case 11: goto resume11;
    case 13: goto resume13;
    case 18: goto resume18;
    case 27: goto resume27;
    case 31: goto resume31;
    case 38: goto resume38;
    case 42: goto resume42;
    case 50: goto resume50;
    default: return 0;
    }
    i[0] = static_cast<int>(j.field("PSQSexSceneEpoch").GetSInt());
    return 11;
resume11:
    return 13;
resume13:
    if (!(b[0])) goto line16;
    return 0;
    goto line16;
line16:
    i[1] = static_cast<int>(0);
line17:
    return 18;
resume18:
    b[0] = i[1] < i[2];
    if (!(b[0])) goto line23;
    b[0] = i[0] == j.field("PSQSexSceneEpoch").GetSInt();
line23:
    if (!(b[0])) goto line54;
    return 27;
resume27:
    b[0] = i[2] == 0;
    if (!(b[0])) goto line34;
    return 31;
resume31:
    b[0] = i[2] == 0;
    b[0] = !b[0];
line34:
    b[1] = static_cast<bool>(b[0]);
    b[0] = !b[1];
    if (!(b[0])) goto line47;
    return 38;
resume38:
    b[0] = i[2] == 0;
    if (!(b[0])) goto line45;
    return 42;
resume42:
    b[0] = i[2] == 0;
    b[0] = !b[0];
line45:
    b[1] = static_cast<bool>(b[0]);
    goto line47;
line47:
    if (!(b[1])) goto line51;
    return 50;
resume50:
    goto line51;
line51:
    i[2] = IntOp(i[1],1,'+');
    i[1] = static_cast<int>(i[2]);
    goto line17;
line54:
    return 0;
}

int ResetSlots(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=3 || f.size()!=1 || b.size()!=1) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[0]) return 0;
    switch(cursor) {
    case 0: break;
    case 1: goto resume1;
    default: return 0;
    }
    return 1;
resume1:
    return 0;
}

int EnsureDeferredDrain(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=5 || f.size()!=1 || b.size()!=3) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[2]) return 0;
    if (cursor && j.integer("PSQSexSceneEpoch")!=i[3]) return 0;
    if (j.integer("FastModeCallbackGeneration")!=i[4]) return 0;
    switch(cursor) {
    case 0: break;
    case 2: goto resume2;
    case 5: goto resume5;
    case 15: goto resume15;
    case 21: goto resume21;
    case 25: goto resume25;
    default: return 0;
    }
    return 2;
resume2:
    if (b[0]) goto line6;
    return 5;
resume5:
line6:
    if (b[0]) goto line10;
    b[0] = i[0] < 0;
line10:
    if (!(b[0])) goto line13;
    b[1] = false; return 0;
    goto line13;
line13:
    return 15;
resume15:
    b[0] = i[1] == i[0];
    if (!(b[0])) goto line19;
    b[1] = false; return 0;
    goto line19;
line19:
    return 21;
resume21:
    b[0] = i[1] == i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line26;
    return 25;
resume25:
    goto line26;
line26:
    b[1] = true; return 0;
    return 0;
}

int IsFastModeClosingScene(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=5 || f.size()!=1 || b.size()!=3) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[2]) return 0;
    switch(cursor) {
    case 0: break;
    case 14: goto resume14;
    default: return 0;
    }
    b[0] = j.field("PPlusThreadID").GetSInt() == i[0];
    b[0] = !b[0];
    if (!(b[0])) goto line5;
    b[1] = false; return 0;
    goto line5;
line5:
    return 14;
resume14:
    b[0] = i[1] == 1;
    b[1] = b[0]; return 0;
    return 0;
}

int FastModeTargetsExhausted(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=7 || f.size()!=2 || b.size()!=4) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[4]) return 0;
    if (cursor && j.integer("PSQSexSceneEpoch")!=i[5]) return 0;
    if (j.integer("FastModeCallbackGeneration")!=i[6]) return 0;
    switch(cursor) {
    case 0: break;
    case 2: goto resume2;
    case 6: goto resume6;
    case 12: goto resume12;
    case 20: goto resume20;
    case 26: goto resume26;
    case 29: goto resume29;
    case 35: goto resume35;
    case 39: goto resume39;
    case 44: goto resume44;
    case 50: goto resume50;
    case 57: goto resume57;
    default: return 0;
    }
    b[0] = static_cast<bool>(false);
    return 2;
resume2:
    b[1] = i[1] < 2;
    if (b[1]) goto line8;
    return 6;
resume6:
    b[1] = i[1] < 0;
line8:
    if (b[1]) goto line15;
    return 12;
resume12:
    b[1] = i[1] == i[2];
    b[1] = !b[1];
line15:
    if (!(b[1])) goto line18;
    b[2] = false; return 0;
    goto line18;
line18:
    i[3] = static_cast<int>(0);
line19:
    return 20;
resume20:
    b[1] = i[3] < i[2];
    if (!(b[1])) goto line71;
    return 26;
resume26:
    if (b[1]) goto line31;
    return 29;
resume29:
    b[1] = i[2] < 0;
line31:
    if (!(b[1])) goto line34;
    b[2] = false; return 0;
    goto line34;
line34:
    return 35;
resume35:
    b[1] = !b[1];
    if (!(b[1])) goto line40;
    return 39;
resume39:
line40:
    if (!(b[1])) goto line68;
    b[0] = static_cast<bool>(true);
    return 44;
resume44:
    b[1] = !b[1];
    if (!(b[1])) goto line48;
    b[2] = false; return 0;
    goto line48;
line48:
    return 50;
resume50:
    b[1] = i[2] == i[0];
    b[1] = !b[1];
    if (!(b[1])) goto line55;
    b[2] = false; return 0;
    goto line55;
line55:
    return 57;
resume57:
    f[0] = static_cast<float>(f[1]);
    b[1] = f[0] == f[0];
    b[1] = !b[1];
    if (b[1]) goto line64;
    b[1] = f[0] > 0.0010000000474974513f;
line64:
    if (!(b[1])) goto line67;
    b[2] = false; return 0;
    goto line67;
line67:
    goto line68;
line68:
    i[2] = IntOp(i[3],1,'+');
    i[3] = static_cast<int>(i[2]);
    goto line19;
line71:
    b[2] = b[0]; return 0;
    return 0;
}

int GetFastModePendingCallbacks(Job& j,int cursor,Ints& i,Floats& f,Bools& b,RE::Actor* subject) {
    if (i.size()!=6 || f.size()!=1 || b.size()!=1) return 0;
    if (cursor && j.integer("PSQLoadEpoch")!=i[3]) return 0;
    switch(cursor) {
    case 0: break;
    case 2: goto resume2;
    case 3: goto resume3;
    default: return 0;
    }
    return 2;
resume2:
    return 3;
resume3:
    i[2] = i[1]; return 0;
    return 0;
}
