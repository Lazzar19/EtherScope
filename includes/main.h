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

struct s_ip_raw{
    
    int8 version:4;
    int8 ihl:4;
    int8 dscp:6;
    int8 icn:2;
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
    
}PACKED;



struct s_ip{
    
    int8 src_addr[4];
    int8 dst_addr[4];
    int16 id;
    types kind;
}PACKED;
typedef struct s_ip ip;

// represents icmp structure obtained directly from network
struct s_icmp_raw{
    int8 type_;
    int8 code_;
    int16 checksum_;
    int8 data[];
}PACKED;

// internal representation of icmp packets
struct s_icmp{
    types kind:3;
    int8* data;
    int16 size;
}PACKED;
typedef struct s_icmp icmp;



icmp* make_icmp(types,const int8*, int16);  // int16 is data size
int8* eval_icmp(icmp*);
void show_icmp(const char*, icmp*);

ip* make_ip(const int8*, const int8*,int16, types, int16*);
void show_ip(const char*, ip* pkt);


int16 checksum_calc(int8*, int16);
int main(int, char**);


