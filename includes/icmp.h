#pragma once

#include "main.h"

struct s_icmp_raw {
    int8 type_;
    int8 code_;
    int16 checksum_;
    int8 data[];
} PACKED;

struct s_icmp {
    types kind:3;
    int8* data;
    int16 size;
} PACKED;
typedef struct s_icmp icmp;

icmp* make_icmp(types, const int8*, int16);
int8* eval_icmp(icmp*);
void show_icmp(const char*, icmp*);

int16 checksum_calc(int8*, int16);
