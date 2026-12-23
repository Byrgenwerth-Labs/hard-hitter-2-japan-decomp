// dsound.c -- the game's sound data, and a debug menu to try it out

#include "common.h"

// volume of each bank, and the bank that each sequence plays on
static u_char sound_jam_vol_1[] = { 255, 255, 255, 255, 255, 255, 255, 255 };
static u_char sound_jam_vol_2[] = { 255 };
static int sound_jam_use_1[] = { 2, 2, 1, 1, 1, 1, 1, 1, 1 };
static int sound_jam_use_2[] = { 0, 0, 0 };
static u_int sound_bds_size_1[6] = { 1431024, 1026000, 720384, 646688, 126592 };
static u_int sound_hds_size_1[6] = { 18352, 15168, 12176, 11360, 1248 };
static u_int sound_sqs_size_1[6] = { 18352, 15168, 12176, 11360, 1248 };
static u_int sound_bds_size_2[6] = { 1431024, 1026000, 720384, 646688, 126592 };
static u_int sound_hds_size_2[6] = { 18352, 15168, 12176, 11360, 1248 };
static u_int sound_sqs_size_2[6] = { 18352, 15168, 12176, 11360, 1248 };
static int sound_vgs_size_1[588] = {
    20246320, 20223776, 20205824, 20179120, 20159488, 20138608, 20117312, 20096848, 20061808, 20029264, 19996720,
    19967504, 19945792, 19925328, 19894864, 19866064, 19834768, 19804720, 19772592, 19740464, 19713952, 19690000,
    19670320, 19642528, 19610048, 19577136, 19548912, 19512160, 19485648, 19453584, 19423664, 19398000, 19363376,
    19330032, 19299248, 19273584, 19243232, 19215648, 19171760, 19134064, 19098048, 19059792, 19039520, 19017552,
    18995024, 18965760, 18921312, 18877984, 18835792, 18793600, 18764896, 18736752, 18703552, 18670352, 18629840,
    18596640, 18566816, 18540912, 18511088, 18487440, 18451424, 18416528, 18373760, 18318640, 18265760, 18246640,
    18225184, 18202304, 18176560, 18150560, 18121712, 18103952, 18081120, 18051648, 18024384, 17993248, 17962128,
    17926720, 17894816, 17859408, 17823232, 17789392, 17755552, 17723648, 17707280, 17688192, 17665232, 17636336,
    17607136, 17573680, 17548432, 17517024, 17486208, 17446304, 17407872, 17373280, 17340368, 17286272, 17248896,
    17195360, 17158544, 17118384, 17077664, 17033040, 16986192, 16924864, 16878576, 16836192, 16782656, 16737488,
    16691200, 16662192, 16615904, 16579648, 16550640, 16505472, 16466992, 16420896, 16378640, 16331008, 16285680,
    16216544, 16154320, 16108480, 16048288, 16011536, 15976064, 15944000, 15920048, 15890128, 15859344, 15828992,
    15787536, 15756752, 15706752, 15652912, 15617856, 15592016, 15559104, 15536432, 15503088, 15475728, 15453056,
    15414592, 15373136, 15341072, 15308592, 15281232, 15254288, 15214976, 15162000, 15120144, 15079456, 15037600,
    14993424, 14961440, 14936432, 14881216, 14832400, 14782992, 14757408, 14731824, 14702160, 14674240, 14650384,
    14625952, 14608496, 14585232, 14553248, 14518944, 14493936, 14470080, 14435776, 14406112, 14377616, 14357248,
    14336304, 14310720, 14288032, 14265920, 14247872, 14228672, 14208880, 14189680, 14143008, 14110528, 14081456,
    14058784, 14037392, 13996368, 13969008, 13932256, 13900192, 13874960, 13846320, 13814688, 13783904, 13760816,
    13732592, 13697536, 13670592, 13647072, 13621408, 13577392, 13531248, 13501568, 13480496, 13443648, 13403920,
    13363728, 13322096, 13280464, 13256992, 13229696, 13208144, 13183728, 13157872, 13136320, 13106160, 13062144,
    13026256, 12963104, 12916704, 12873104, 12847520, 12819600, 12778336, 12734736, 12702256, 12666784, 12629168,
    12595392, 12556496, 12531696, 12497504, 12466720, 12432096, 12405584, 12374384, 12347024, 12319664, 12288272,
    12256288, 12213280, 12167936, 12134208, 12091776, 12042960, 12000528, 11956928, 11920880, 11883088, 11848208,
    11813328, 11789472, 11762720, 11728992, 11697600, 11664464, 11615056, 11567984, 11529040, 11493584, 11464512,
    11434272, 11402880, 11369152, 11334288, 11306400, 11278512, 11254096, 11234320, 11212224, 11185104, 11148320,
    11120032, 11094080, 11067344, 11037984, 11007648, 10988608, 10971648, 10947840, 10923728, 10889248, 10870800,
    10847408, 10827424, 10796864, 10765968, 10751104, 10734192, 10715408, 10700704, 10681216, 10653664, 10621872,
    10605056, 10587408, 10566240, 10546912, 10519088, 10485744, 10448496, 10433520, 10407760, 10375792, 10350720,
    10323344, 10296208, 10275408, 10252400, 10211152, 10162864, 10108608, 10053072, 10006064, 9984752, 9958400,
    9934640, 9910224, 9883920, 9861728, 9844592, 9817968, 9790704, 9765024, 9742832, 9715888, 9692736, 9669904,
    9648336, 9617808, 9596080, 9568480, 9536496, 9519168, 9490112, 9458704, 9430528, 9402928, 9388224, 9384176,
    9356000, 9328400, 9287904, 9251216, 9219232, 9190464, 9160240, 9130304, 9109024, 9076848, 9044384, 9021152,
    8988688, 8949792, 8929072, 8906944, 8875600, 8852368, 8827168, 8800016, 8775664, 8748512, 8720800, 8689728,
    8660896, 8631792, 8601280, 8590624, 8577440, 8548608, 8517264, 8498224, 8478240, 8460784, 8433520, 8403408,
    8382160, 8361232, 8353088, 8339440, 8323568, 8308656, 8280448, 8253184, 8225920, 8197712, 8172032, 8145408,
    8121312, 8094688, 8067424, 8039536, 8009424, 7986912, 7940032, 7890928, 7860496, 7831024, 7811360, 7788528,
    7768544, 7743808, 7720656, 7698768, 7677840, 7656912, 7629968, 7613632, 7586368, 7560048, 7512848, 7464384,
    7444400, 7422208, 7396848, 7369584, 7346128, 7321392, 7295088, 7269408, 7222256, 7187952, 7160080, 7113648,
    7060784, 7012912, 6971376, 6945632, 6918464, 6881232, 6843984, 6804528, 6759072, 6713312, 6664800, 6618336,
    6569824, 6552400, 6537264, 6521168, 6507264, 6491392, 6472880, 6441824, 6366192, 6315760, 6273744, 6255312,
    6220928, 6149568, 6122352, 6085808, 6069200, 6052784, 6035440, 6005600, 5986368, 5955968, 5936800, 5888704,
    5870928, 5823632, 5786432, 5741760, 5675744, 5608000, 5528752, 5484272, 5416096, 5387648, 5358384, 5329200,
    5311936, 5251408, 5204704, 5131344, 5074880, 5020240, 4955872, 4919232, 4883200, 4847392, 4816336, 4784144,
    4735248, 4700752, 4661808, 4623728, 4582624, 4549056, 4515888, 4482864, 4434304, 4407344, 4381264, 4320240,
    4260112, 4227200, 4165424, 4112496, 4054896, 3995856, 3918768, 3872320, 3796000, 3721904, 3649232, 3572976,
    3496864, 3431728, 3382608, 3315376, 3243776, 3215344, 3135440, 3051408, 3025472, 2999184, 2933264, 2898896,
    2837264, 2767760, 2738656, 2706464, 2624528, 2591584, 2567392, 2498048, 2466480, 2412608, 2331712, 2307344,
    2252704, 2209040, 2166256, 2121072, 2065904, 2001808, 1977232, 1937296, 1879104, 1813248, 1747872, 1682480,
    1614592, 1565200, 1531424, 1504240, 1466784, 1425968, 1363728, 1340688, 1281152, 1219520, 1188656, 1156512,
    1115840, 1089104, 1035600, 988016, 922800, 879536, 855328, 815504, 793376, 737680, 711744, 657504, 615408,
    588720, 525200, 485040, 419152, 360560, 305920, 241920, 215472, 163248, 122256, 81584, 30432, 22528, 14608,
    6624
};
static SoundStrData sound_str_data[] = {
    { "\\SOUND\\C01.INT;1", 1 },
    { "\\SOUND\\C02.INT;1", 1 },
    { "\\SOUND\\C03.INT;1", 1 },
    { "\\SOUND\\C04.INT;1", 1 },
    { "\\SOUND\\C05.INT;1", 1 },
    { "\\SOUND\\C06.INT;1", 1 },
    { "\\SOUND\\C07.INT;1", 1 },
    { "\\SOUND\\C08.INT;1", 1 },
    { "\\SOUND\\C09.INT;1", 1 },
    { "\\SOUND\\C10.INT;1", 1 },
    { "\\SOUND\\M01.INT;1", 1 },
    { "\\SOUND\\GOVER.INT;1", 1 },
    { "\\SOUND\\ENDING.INT;1", 1 },
    { "\\SOUND\\WIN.INT;1", 1 },
    { "\\SOUND\\LOST.INT;1", 1 },
    { "\\SOUND\\M02.INT;1", 1 },
    { "\\SOUND\\OPENING.INT;1", 1 },
    { NULL, -1 }
};
static char *sound_file_name[2][3] = {
    { "cdrom0:/sound/tennis_h.vgs", "\\SOUND\\TENNIS_B.VGS;1", "cdrom0:/sound/golfplay.sqs" },
    { "cdrom0:/sound/golfplay.hds", "cdrom0:/sound/golfplay.bds", "cdrom0:/sound/golfplay.sqs" }
};
static SoundData sound_data[2] = {
    {
        "cdrom0:/sound/tennis_h.vgs", "\\SOUND\\TENNIS_B.VGS;1", "cdrom0:/sound/golfplay.sqs",
        "\\SOUND\\TEN_NRT.VGS;1", sound_jam_vol_1, (u_int *) sound_jam_use_1, sound_bds_size_1, sound_hds_size_1,
        sound_sqs_size_1, (u_int *) sound_vgs_size_1, 40960, 0x50000, sound_str_data
    },
    {
        "cdrom0:/sound/golfplay.hds", "cdrom0:/sound/golfplay.bds", "cdrom0:/sound/golfplay.sqs",
        "\\SOUND\\GOLFENG2.VGS;1", sound_jam_vol_2, (u_int *) sound_jam_use_2, sound_bds_size_2, sound_hds_size_2,
        sound_sqs_size_2, (u_int *) sound_vgs_size_1, 40960, 0x50000, sound_str_data
    }
};
// the number of effects in each bank, and their names. The last name of a bank is that of its number of effects
static int dsound_jam_program_num[] = { 14, 23, 3, 86, 5 };
static char *dsound_se_name[5][128] = {
    {
        "DSOUND_SE_SHOT_FLAT_H", "DSOUND_SE_SHOT_FLAT_N", "DSOUND_SE_SHOT_SPIN", "DSOUND_SE_SHOT_SLICE",
        "DSOUND_SE_SMASH_H", "DSOUND_SE_SMASH_N", "DSOUND_SE_VOLLEY_H", "DSOUND_SE_VOLLEY_N", "DSOUND_SE_LOB",
        "DSOUND_SE_SERVE_FLAT_H", "DSOUND_SE_SERVE_FLAT_N", "DSOUND_SE_SERVE_SPIN", "DSOUND_SE_SERVE_SLICE",
        "DSOUND_SE_DUMMY_1", "DSOUND_JAM_1_NUM"
    },
    {
        "DSOUND_SE_BOUND_HARD", "DSOUND_SE_BOUND_GRASS", "DSOUND_SE_BOUND_CLAY", "DSOUND_SE_BOUND_ROOM",
        "DSOUND_SE_DUMMY_2", "DSOUND_SE_HIT_NET", "DSOUND_SE_HIT_POLE", "DSOUND_SE_HIT_FENCE", "DSOUND_SE_DUMMY_3",
        "DSOUND_SE_SPIKE_HARD", "DSOUND_SE_SPIKE_GRASS", "DSOUND_SE_SPIKE_CLAY_SHORT", "DSOUND_SE_SPIKE_CLAY_LONG",
        "DSOUND_SE_SPIKE_ROOM", "DSOUND_SE_DUMMY_4", "DSOUND_SE_ETC_HOISTLE", "DSOUND_SE_ETC_HANDCLAP_SMALL",
        "DSOUND_SE_ETC_HANDCLAP_BIG", "DSOUND_SE_ETC_AHH", "DSOUND_SE_ETC_OHH", "DSOUND_SE_ETC_HANDCLAP_BIG_LOOP",
        "DSOUND_SE_ETC_HANDCLAP_MID_LOOP", "DSOUND_SE_ETC_HANDCLAP_SMALL_LOOP", "DSOUND_JAM_2_NUM"
    },
    { "DSOUND_SE_SYS_DECIDE", "DSOUND_SE_SYS_CHOICE", "DSOUND_SE_SYS_CANSEL", "DSOUND_JAM_3_NUM" },
    {
        "DSOUND_SE_VOICE_0_15", "DSOUND_SE_VOICE_0_30", "DSOUND_SE_VOICE_0_40", "DSOUND_SE_VOICE_15_0",
        "DSOUND_SE_VOICE_15_ALL", "DSOUND_SE_VOICE_15_30", "DSOUND_SE_VOICE_15_40", "DSOUND_SE_VOICE_30_0",
        "DSOUND_SE_VOICE_30_15", "DSOUND_SE_VOICE_30_30", "DSOUND_SE_VOICE_30_40", "DSOUND_SE_VOICE_40_0",
        "DSOUND_SE_VOICE_40_15", "DSOUND_SE_VOICE_40_30", "DSOUND_SE_VOICE_DUCE", "DSOUND_SE_VOICE_GAME",
        "DSOUND_SE_VOICE_AD_SERVER", "DSOUND_SE_VOICE_AD_RECEIVER", "DSOUND_SE_VOICE_GAMESET",
        "DSOUND_SE_VOICE_GAME_SET", "DSOUND_SE_VOICE_GAMESET_MATCH", "DSOUND_SE_VOICE_GAME_COUNT",
        "DSOUND_SE_VOICE_SET_COUNT", "DSOUND_SE_VOICE_0", "DSOUND_SE_VOICE_1", "DSOUND_SE_VOICE_2",
        "DSOUND_SE_VOICE_3", "DSOUND_SE_VOICE_4", "DSOUND_SE_VOICE_5", "DSOUND_SE_VOICE_6", "DSOUND_SE_VOICE_7",
        "DSOUND_SE_VOICE_8", "DSOUND_SE_VOICE_9", "DSOUND_SE_VOICE_10", "DSOUND_SE_VOICE_11", "DSOUND_SE_VOICE_12",
        "DSOUND_SE_VOICE_13", "DSOUND_SE_VOICE_14", "DSOUND_SE_VOICE_15", "DSOUND_SE_VOICE_16",
        "DSOUND_SE_VOICE_17", "DSOUND_SE_VOICE_18", "DSOUND_SE_VOICE_19", "DSOUND_SE_VOICE_20",
        "DSOUND_SE_VOICE_0", "DSOUND_SE_VOICE_1", "DSOUND_SE_VOICE_2", "DSOUND_SE_VOICE_3", "DSOUND_SE_VOICE_4",
        "DSOUND_SE_VOICE_5", "DSOUND_SE_VOICE_6", "DSOUND_SE_VOICE_7", "DSOUND_SE_VOICE_8", "DSOUND_SE_VOICE_9",
        "DSOUND_SE_VOICE_10", "DSOUND_SE_VOICE_11", "DSOUND_SE_VOICE_12", "DSOUND_SE_VOICE_13",
        "DSOUND_SE_VOICE_14", "DSOUND_SE_VOICE_15", "DSOUND_SE_VOICE_16", "DSOUND_SE_VOICE_17",
        "DSOUND_SE_VOICE_18", "DSOUND_SE_VOICE_19", "DSOUND_SE_VOICE_20", "DSOUND_SE_VOICE_1", "DSOUND_SE_VOICE_2",
        "DSOUND_SE_VOICE_3", "DSOUND_SE_VOICE_4", "DSOUND_SE_VOICE_5", "DSOUND_SE_VOICE_6", "DSOUND_SE_VOICE_7",
        "DSOUND_SE_VOICE_8", "DSOUND_SE_VOICE_9", "DSOUND_SE_VOICE_10", "DSOUND_SE_VOICE_B_OUT",
        "DSOUND_SE_VOICE_B_LET", "DSOUND_SE_VOICE_B_FAULT", "DSOUND_SE_VOICE_M01", "DSOUND_SE_VOICE_M02",
        "DSOUND_SE_VOICE_M03", "DSOUND_SE_VOICE_M04", "DSOUND_SE_VOICE_F01", "DSOUND_SE_VOICE_F02",
        "DSOUND_SE_VOICE_F03", "DSOUND_SE_VOICE_F04", "DSOUND_JAM_4_NUM"
    },
    {
        "DSOUND_SE_MINI_HIT_PYLON", "DSOUND_SE_MINI_BUZZER", "DSOUND_SE_MINI_FIRE", "DSOUND_SE_MINI_MISS",
        "DSOUND_SE_MINI_BURST", "DSOUND_JAM_5_NUM"
    }
};
static int dsound_stage;
static char sound_file_name_buff[3][128];

/*
================
DSOUND_InitModule
================
*/
void DSOUND_InitModule(void)
{
    sceSifInitRpc(0);
    sceSifInitIopHeap();
    sound_LoadModule();

    Sound_Init();
}

/*
================
DSOUND_DebugPrint
================
*/
void DSOUND_DebugPrint(void)
{
    printf("DSOUND > -hds_name-[%s]\n", sound_data[dsound_stage].hds_name);
    printf("DSOUND > -bds_name-[%s]\n", sound_data[dsound_stage].bds_name);
    printf("DSOUND > -sqs_name-[%s]\n", sound_data[dsound_stage].sqs_name);
}

/*
================
DSOUND_InitData

Loads the sound data of a stage: 0 is the game's own. guess: 1, whose files are called golf, is a left-over of another game
================
*/
void DSOUND_InitData(int stage_no)
{
    int i;
    static int first = 1;
    SoundData tmp_sound_data;

    dsound_stage = stage_no;

    for (i = 0; i < 3; i++) {
        strcpy(sound_file_name_buff[i], sound_file_name[stage_no][i]);

        Cdrom_ConvCdFname(sound_file_name_buff[i], 1);

        printf("DSOUND > -name-[%s]\n", sound_file_name_buff[i]);
    }

    tmp_sound_data = sound_data[stage_no];
    tmp_sound_data.hds_name = sound_file_name_buff[0];
    tmp_sound_data.bds_name = sound_file_name_buff[1];
    tmp_sound_data.sqs_name = sound_file_name_buff[2];

    for (i = 0; i < 4; i++) {
        printf("DSOUND > -str_name-[%s] -str_type-[%d]\n", sound_data[stage_no].str_data[i].name,
                sound_data[stage_no].str_data[i].type);
    }

    Sound_InitData(&tmp_sound_data);

    if (first) {
        first = 0;
    }
}

/*
================
DSOUND_DebugMenuSe

Sound effects. Right and left choose the bank, up and down the effect, triangle and cross the pitch, and circle plays
it. flgFirst starts the menu afresh
================
*/
void DSOUND_DebugMenuSe(int flgFirst)
{
    static int prev_jam_no;
    static int prev_se_no;
    static int prev_pitch;
    static int se_no;
    static int jam_no;
    static int pitch;

    if (flgFirst) {
        prev_jam_no = -1;
        prev_se_no = -1;
        prev_pitch = -1;

        se_no = 0;
        jam_no = 0;
        pitch = 60;
    }

    if (IPT_dbg_pad->btn_r & 0x2000) {
        if (++jam_no >= 5) {
            jam_no = 0;
        }
        pitch = 60;
        se_no = 0;
    } else if (IPT_dbg_pad->btn_r & 0x8000) {
        if (--jam_no < 0) {
            jam_no = 4;
        }
        pitch = 60;
        se_no = 0;
    }

    if (IPT_dbg_pad->btn_r & 0x1000) {
        if (++se_no == dsound_jam_program_num[jam_no]) {
            se_no = 0;
        }
    } else if (IPT_dbg_pad->btn_r & 0x4000) {
        if (--se_no < 0) {
            se_no = dsound_jam_program_num[jam_no] - 1;
        }
    }

    if (IPT_dbg_pad->btn_r & 0x10) {
        if (++pitch == 128) {
            pitch = 0;
        }
    } else if (IPT_dbg_pad->btn_r & 0x40) {
        if (--pitch < 0) {
            pitch = 127;
        }
    }

    if (IPT_dbg_pad->btn_r & 0x20) {
        Sound_PlaySeParam(jam_no * 1000 + se_no, 127, pitch, 64);
    }

    if (prev_jam_no != jam_no || prev_se_no != se_no || prev_pitch != pitch) {
        printf("dsound_se_name[ %s ] pitch[ %d ]\n", dsound_se_name[jam_no][se_no], pitch);
    }

    prev_jam_no = jam_no;
    prev_se_no = se_no;
    prev_pitch = pitch;
}

/*
================
DSOUND_DebugMenuStream

Music. Up and down choose the stream, circle plays it, cross stops it
================
*/
void DSOUND_DebugMenuStream(int flgFirst)
{
    static int prev_stream_no;
    static int stream_no;

    if (flgFirst) {
        prev_stream_no = -1;
        stream_no = 0;
    }

    if (IPT_dbg_pad->btn_r & 0x1000) {
        if (++stream_no >= 17) {
            stream_no = 0;
        }
    } else if (IPT_dbg_pad->btn_r & 0x4000) {
        if (--stream_no < 0) {
            stream_no = 16;
        }
    }

    if (IPT_dbg_pad->btn_r & 0x20) {
        Sound_PlayStream(stream_no, 0);
    }

    if (IPT_dbg_pad->btn_r & 0x40) {
        Sound_StopStream(stream_no);
    }

    if (prev_stream_no != stream_no) {
        printf("stream_no[ %d ]\n", stream_no);
    }

    prev_stream_no = stream_no;
}

/*
================
DSOUND_DebugMenuVag

Voice clips. Up and down choose the clip, circle plays it, cross stops it
================
*/
void DSOUND_DebugMenuVag(int flgFirst)
{
    static int prev_vag_no;
    static int vag_no;

    if (flgFirst) {
        prev_vag_no = -1;
        vag_no = 0;
    }

    if (IPT_dbg_pad->btn_r & 0x1000) {
        if (++vag_no >= 587) {
            vag_no = 0;
        }
    } else if (IPT_dbg_pad->btn_r & 0x4000) {
        if (--vag_no < 0) {
            vag_no = 586;
        }
    }

    if (IPT_dbg_pad->btn_r & 0x20) {
        Sound_RequestVagPlay(vag_no);
    }

    if (IPT_dbg_pad->btn_r & 0x40) {
        Sound_ClearVagRequest();
    }

    if (prev_vag_no != vag_no) {
        printf("vag_no[ %d ]\n", vag_no);
    }

    prev_vag_no = vag_no;
}

/*
================
DSOUND_DebugMenu

Shows the three menus in turn: select goes on to the next, start leaves. Nobody calls it in this release
================
*/
void DSOUND_DebugMenu(void)
{
    int mode = 0;
    int first = 1;

    while (1) {
        IPT_Exec();
        Sound_Exec();

        if (IPT_dbg_pad->btn_r & 0x100) {
            DSOUND_InitData(0);
            mode++;
            mode %= 3;
            first = 1;

            printf("DEBUG_MODE[ %d ]\n", mode);
        }

        if (IPT_dbg_pad->btn_r & 0x800) {
            break;
        }

        switch (mode) {
        case 0:
            DSOUND_DebugMenuSe(first);
            break;
        case 1:
            DSOUND_DebugMenuStream(first);
            break;
        case 2:
            DSOUND_DebugMenuVag(first);
            break;
        case 3:
            break;
        }

        if (first) {
            first = 0;
        }
        MAIN_WaitVSync(1);
    }
}

/*
================
DSOUND_Exec
================
*/
void DSOUND_Exec(void)
{
    Sound_Exec();
}

/*
================
DSOUND_Quit
================
*/
void DSOUND_Quit(void)
{
}

/*
================
DSOUND_GetVoiceSize

Returns the number of bytes of a voice clip
================
*/
int DSOUND_GetVoiceSize(int no)
{
    return sound_vgs_size_1[no] - sound_vgs_size_1[no + 1];
}
