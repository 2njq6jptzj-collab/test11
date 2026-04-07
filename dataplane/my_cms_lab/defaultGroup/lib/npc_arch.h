/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2024. All rights reserved.
 * Description: NPC lib库接口头文件
 */

#ifndef HELIUM_ARCH_H
#define HELIUM_ARCH_H

typedef uint<8> STATUS_T;

/******************start: Predefined Channel Numbers******************/
#define  CPU_CHANNEL0             126
#define  CPU_CHANNEL1             255
#define  LOOPBACK_CHANNEL0        36
#define  LOOPBACK_CHANNEL1        52
#define  LOOPBACK_CHANNEL2        228
#define  LOOPBACK_CHANNEL3        244
#define  MC_LOOPBACK_CHANNEL0     33
#define  MC_LOOPBACK_CHANNEL1     49
#define  MC_LOOPBACK_CHANNEL2     225
#define  MC_LOOPBACK_CHANNEL3     241
/******************end: Predefined Channel Numbers******************/

/******************start: IO status definitions******************/
enum TBL_LOOKUP_STATUS_E {
    TBL_LOOKUP_HIT  = 0,
    TBL_LOOKUP_MISS = 1
};

enum TBL_INSERT_STATUS_E {
    TBL_INSERT_SUCCESS       = 0,
    TBL_INSERT_NO_SPACE      = 16,
    TBL_INSERT_LOCK_FAIL     = 17,
    TBL_INSERT_ALREADY_EXIST = 18
};

enum TBL_DELETE_STATUS_E {
    TBL_DELETE_SUCCESS = 0
    //... all other values considerd failure
};

enum TBL_WRITE_STATUS_E {
    TBL_WRITE_SUCCESS = 0
    //... all other values considerd failure
};

enum TBL_READ_STATUS_E {
    TBL_READ_SUCCESS = 0
    //... all other values considerd failure
};

enum TBL_BIT_OPC_STATUS_E {
    TBL_BIT_STS_CLR = 0,
    TBL_BIT_STS_SET = 1
    //... all other values considerd failure
};

enum COUNTER_OPC_STATUS_E {
    COUNTER_OPC_SUCCESS   = 0,
    COUNTER_OPC_UNDERFLOW = 3
    //... all other values considerd failure
};

enum METER_OPC_STATUS_E {
    METER_OPC_SUCCESS = 0
    //... all other values considerd failure
};

enum HASH_OPC_STATUS_E {
    HASH_OPC_SUCCESS = 0
    //... all other values considerd failure
};

enum DIV_OPC_STATUS_E {
    DIV_OPC_SUCCESS = 0
    //... all other values considerd failure
};

enum LOCK_OPC_STATUS_E {
    LOCK_OPC_SUCCESS = 0,
    LOCK_GET_FAILURE = 1
    //... all other values considerd failure
};

enum FIFO_OPC_STATUS_E {
    FIFO_OPC_SUCCESS = 0,
    FIFO_PUSH_FULL   = 1,
    FIFO_POP_EMPTY   = 1
    //... all other values considerd failure
};

enum TRANSINFO_OPC_STATUS_E {
    TRANSINFO_OPC_SUCCESS     = 0,
    TRANSINFO_OPC_LEG_ILLEGAL = 1   //trying to get/set illegal length of transinfo
};
/******************end: IO status definitions******************/

/******************start: predefined enum definitions******************/
enum PORT_TYPE_E {
    PORT_TYPE_ETH   = 0,
    PORT_TYPE_CPU   = 1,
    PORT_TYPE_LB    = 2,
    PORT_TYPE_MC_LB = 3
};

enum HASH_ALG_E {
    CRC0    = 0,
    CRC1    = 1,
    CRC2    = 2,
    CRC_ALL = 3
};

enum TIMER_MODE_E {
    TIMER_MODE_NS = 0,
    TIMER_MODE_S = 1
};

enum EM_DELETE_OP_TYPE_E {
    DELETE_BY_KEY = 0,
    DELETE_BY_INDEX = 1
};

enum PKT_COPY_EDIT_TYPE_E {
    PKT_COPY_ORI = 0,
    PKT_COPY_MDF = 1
};

enum TBL_WRITE_COND_E {
    WRITE_ALWAYS_TRUE  = 0,
    WRITE_ALWAYS_FALSE = 1,
    WRITE_WHEN_NE      = 2,
    WRITE_WHEN_EQ      = 3,
    WRITE_WHEN_LT      = 4,
    WRITE_WHEN_LE      = 5,
    WRITE_WHEN_GT      = 6,
    WRITE_WHEN_GE      = 7
};

enum ERROR_FLAG_E {
    ERROR_PACKET_PARSING_EXCEEDED = 1 << 0
};
/******************end: predefined enum definitions******************/

/******************start: predefined structure definitions******************/
struct NPC_INTRINSIC_METADATA_S {
    uint<9>  InSubChan;
    uint<4>  PortType;
    uint<14> PacSize;
    uint<12> ReplicateSN;
    uint<32> RxTimestampS;
    uint<32> RxTimestampNs;
};

struct NPC_INTRINSIC_TM_METADATA_S {
    uint<9>  OutSubChan;
    uint<16> Sqid;
    uint<1>  DropFlag;
    uint<4>  Qindex;
    uint<2>  Color;
};

/**************start: 2Byte MSB of trans in/out info definition***********/
struct NPC_COMMON_TRANS_INFO_S {
    uint<12> Rsvd;           //user-defined
    uint<4>  TransHdrLen;    //0:2B; 1:4B; 2:6B; 3:8B; ... maximum 16B supported
};

struct NPC_MC_TRANS_INFO_S {
    uint<12> ReplicateNum;   //number to replicate
    uint<4>  TransHdrLen;    //0:2B; 1:4B; 2:6B; 3:8B; ... maximum 16B supported
};

struct NP2CP_TRANS_INFO_S {
    uint<8> InChan;
    uint<4> Priority;
    uint<4> Len;
};

struct CP2NP_TRANS_INFO_S {
    uint<8> OutChan;
    uint<4> Priority;
    uint<4> Len;
};

/**************end: 2Byte MSB of trans in/out info definition***********/
/******************end: predefined structure definitions******************/

NPC_INTRINSIC_METADATA_S    npc_intrinsic_metadata;
NPC_INTRINSIC_TM_METADATA_S npc_intrinsic_tm_metadata;

uint<16> npc_intrinsic_error_flag;

#endif