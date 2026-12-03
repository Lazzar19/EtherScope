#pragma once

#include "main.h"
#include "../includes/icmp.h"

struct s_ip_raw {
    
    int8 version:4;
    int8 ihl:4; // ip header len 
    int8 dscp:6;
    int8 ecn:2;
    int16 total_length;
    int16 id;
    int8 flags:3;
    int16 fragment_offset:13;
    int8 ttl;
    int8 protocol;
    int16 checksum;
    int8 src_addr[4];
    int8 dst_addr[4];
    int8 options[];

} PACKED;

struct s_ip {

    int8 src_addr[4];
    int8 dst_addr[4];
    int16 id;
    types kind;
    icmp* data;

} PACKED;
typedef struct s_ip ip;

ip* make_ip(const int8*, const int8*, int16, types, int16*);
void show_ip(const char*, ip*);
int8* eval_ip(ip* pkt);
int16 checksum_calc_ip(int8*, int16);
