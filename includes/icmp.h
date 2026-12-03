#pragma once

#include "main.h"

// represents icmp structure obtained directly from network
struct s_icmp_raw {
    int8 type_;
    int8 code_;
    int16 checksum_;
    int8 data[];
} PACKED;

// internal representation of icmp packets
struct s_icmp {
    types kind:3;
    int8* data;
    int16 size;
} PACKED;
typedef struct s_icmp icmp;

icmp* make_icmp(types, const int8*, int16);  // int16 is data size
int8* eval_icmp(icmp*);
void show_icmp(const char*, icmp*);

int16 checksum_calc_icmp(int8*, int16);
