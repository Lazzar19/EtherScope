#pragma once

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <assert.h>


#include "../includes/utils.h"

#define PACKED __attribute__((packed))

#define show_pkt(x) \
    _Generic((x), \
        ip*: show_ip, \
        icmp*: show_icmp \
    )(#x, (x))

typedef unsigned char int8;
typedef unsigned short int int16;
typedef unsigned int int32;
typedef unsigned long long int int64;

#define $1 (int8 *)
#define $2 (int16)
#define $4 (int32)
#define $8 (int64)
#define $c (char*)
#define $i (int*)

enum icmp_type {
    unassigned = 0,
    echo, 
    echo_reply,
    icmp_type,
    tcp,
    udp
}PACKED;
typedef enum icmp_type types;

int main(int, char**);


