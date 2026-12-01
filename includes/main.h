#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <assert.h>


#include "../includes/utils.h"

#define PACKED __attribute__((packed))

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
    unassigned,
    echo, 
    echo_reply,
    icmp,
    tcp,
    udp
};
typedef enum icmp_type types;

struct s_ip{

    int8 src_addr[4];
    int8 dst_addr[4];
    int16 protocol;
    types kind;
};


// represents icmp structure obtained directly from network
struct s_icmp_raw{
    int8 type_;
    int8 code_;
    int16 checksum_;
    int8 data[];
}packed;

// internal representation of icmp packets
struct s_icmp{
    types kind;
    int8* data;
    int16 size;
};
typedef struct s_icmp icmp;



icmp* make_icmp(types,const int8*, int16);  // int16 is data size
int8* eval_icmp(icmp*);
void show_icmp(icmp*);


int16 checksum_calc(int8*, int16);
int main(int, char**);


