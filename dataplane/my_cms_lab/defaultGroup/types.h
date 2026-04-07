/*
 * Copyright (c) Thor 2024. All rights reserved.
 * Description：Simple types + CMS Macro
 */

#ifndef __TYPES_H__
#define __TYPES_H__

#include "lib/headers.h"
#include "types_constant.h"

typedef uint<32> TIME_T;
typedef uint<16> TIME_HALF_T;

#define PORT_48       220
#define PORT_49       232
#define PORT_50       236
#define PORT_51       248
#define PORT_52       0
#define PORT_53       4
#define PORT_54       8
#define PORT_55       12
#define SEND_TO_CPU   0

#define FLOW_LOC_MSB  21
#define FLOW_TBL_SIZE (1 << FLOW_LOC_MSB)
#define BIN_PER_PKT   64
#define BG_THREAD_NUM 8
#define IDX_MSB       24
#define TIMEOUT       4096
#define TIME_WINDOW   50000 

// ====== 新增：CMS 每一行的桶数量 ======
#define CMS_WIDTH     4096 
// ===================================

typedef uint<FLOW_LOC_MSB> FLOW_IDX;
typedef uint<8> FLOW_VAL;

struct FLOW_KEY {
    TIME_T      time;
    IPV4_ADDR_T src_addr;
    IPV4_ADDR_T dst_addr;
    L4PORT_T    src_port;
    L4PORT_T    dst_port;
    uint<8>     protocol;
};

struct KEYS_S {
    L4PORT_T src_port;
    L4PORT_T dst_port;
    TIME_T   time;
};

struct FLOW_VAL_IDX {
    FLOW_VAL val;
    FLOW_IDX idx;
};

struct FLOW_KEY_VAL {
    FLOW_KEY cle; 
    FLOW_VAL val;
    uint<1>  valid;
};

struct REPORT_HEADER {
    uint<64> rsvd0;
    uint<32> rsvd1;
    uint<16> null0;
    uint<16> rsvd2;
    uint<16> null1;
    uint<16> type;
};

struct REPORT {
    FLOW_KEY cle;
    uint<24> pkt;
};

#endif /* __TYPES_H__ */