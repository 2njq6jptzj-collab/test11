/*
 * Copyright (c) Thor 2024. All rights reserved.
 * Description：Universal headers
 */

#ifndef __HEADERS_H__
#define __HEADERS_H__

typedef uint<8>   CHANNEL_T;
typedef uint<48>  MAC_ADDR_T;
typedef uint<12>  VLAN_ID_T;
typedef uint<32>  IPV4_ADDR_T;
typedef uint<128> IPV6_ADDR_T;
typedef uint<16>  L4PORT_T;

#define ETHERTYPE_VLAN  0x8100
#define ETHERTYPE_IPV4  0x0800
#define ETHERTYPE_IPV6  0x86dd

#define IP_PROTOCOL_IPV4 4
#define IP_PROTOCOL_TCP  6
#define IP_PROTOCOL_UDP  17
#define IP_PROTOCOL_GRE  47

struct ETHERNET_H {
    MAC_ADDR_T dst_addr;
    MAC_ADDR_T src_addr;
    uint<16>   ether_type;
};

struct VLAN_TAG_H {
    uint<3>   pcp;
    uint<1>   cfi;
    VLAN_ID_T vid;
    uint<16>  ether_type;
};

struct MPLS_H {
    uint<20> label;
    uint<3>  exp;
    uint<1>  bos;
    uint<8>  ttl;
};

struct IPV4_H {
    uint<4>  version;     // Version
    uint<4>  ihl;         // Internet Header Length
    uint<6>  diffserv;    // Differentiated Services Code Point
    uint<2>  ecn;         // Explicit Congestion Notification, 00: not capable; 01/10: capable; 11: congestion experienced
    uint<16> total_len;   // Total Length, in bytes
    uint<16> id;          // Identification
    union {
        uint<3> flags;    // Flags
        struct {
            uint<1>  R;   // Reserved
            uint<1>  DF;  // Don't Fragment
            uint<1>  MF;  // More Fragments
        };
    };
    uint<13> frag_offset; // Fragment Offset
    uint<8>  ttl;         // Time to Live
    uint<8>  protocol;    // Protocol
    uint<16> checksum;    // Header Checksum
    IPV4_ADDR_T src_addr; // Source Address
    IPV4_ADDR_T dst_addr; // Destination Address
};

struct IPV6_H {
    uint<4>     version;
    uint<8>     traffic_class;
    uint<20>    flow_label;
    uint<16>    payload_len;
    uint<8>     next_hdr;
    uint<8>     hop_limit;
    IPV6_ADDR_T src_addr;
    IPV6_ADDR_T dst_addr;
};

struct TCP_H {
    L4PORT_T src_port;    // Source Port
    L4PORT_T dst_port;    // Destination Port
    uint<32> seq_no;      // Sequence Number
    uint<32> ack_no;      // Acknowledgment Number
    uint<4>  data_offset; // Data Offset, header size in 32-bit words
    uint<4>  rsvd;        // Reserved
    union {
        uint<8> flags;    // Flags
        struct {
            uint<1> CWR;  // Congestion Window Reduced, CC had responded to ECE
            uint<1> ECE;  // ECN-Echo, SYN=1: ECN capable; SYN=0: ECN received
            uint<1> URG;  // Urgent Pointer field is significant
            uint<1> ACK;  // Acknowledgmnet field is significant
            uint<1> PSH;  // Push Function
            uint<1> RST;  // Reset the connection
            uint<1> SYN;  // Synchronize Sequence Numbers
            uint<1> FIN;  // Finish
        };
    };
    uint<16> window;      // Receive Window
    uint<16> checksum;    // Checksum
    uint<16> urgent_ptr;  // Urgent Pointer
};

struct UDP_H {
    L4PORT_T src_port;
    L4PORT_T dst_port;
    uint<16> length;
    uint<16> checksum;
};

struct ICMP_H {
    uint<8>  type;
    uint<8>  code;
    uint<16> checksum;
};

NPCHeader<ETHERNET_H> ethernet;
NPCHeader<VLAN_TAG_H> vlan1;
NPCHeader<VLAN_TAG_H> vlan2;
NPCHeader<IPV4_H>     ipv4;
NPCHeader<TCP_H>      tcp;
NPCHeader<UDP_H>      udp;

#endif /* __HEADERS__ */