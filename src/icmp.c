#include "../includes/icmp.h"

int16 checksum_calc_icmp(int8* pkt, int16 packet_len) {
    // reading message like 16bits word, two by two bytes
    // collecting all the words ( sum )
    // carry included
    // ~ bitwise
    int16* ptr;
    int16 sum, carry, remaining_bytes;
    int32 word, acc = 0;

    for(ptr = (int16*)pkt, remaining_bytes = packet_len; remaining_bytes; remaining_bytes -= 2, ptr++) {
        // n -= 2 stands for two by two bytes
        word = *ptr;
        acc += word;
    }
    carry = ((acc & 0xffff0000) >> 16);
    sum = (acc & 0x0000ffff);

    return ntohs(~(sum + carry)); // mandatory to use nthos
}

icmp* make_icmp(types kind, const int8* data, int16 size) {
    int16 n;
    icmp* p;

    if(!data || size == 0)
        return (icmp*)0;

    n = sizeof(struct s_icmp) + size;
    p = (icmp*) malloc($i n);

    assert(p);
    zero($1 p, n);

    p->kind = kind;
    p->size = size;
    p->data = $1 data;

    return p;
}

// serialization of internal icmp object into array of bytes that can be sent over the network
int8* eval_icmp(icmp* icmp_pkt) {
    
    if(!icmp_pkt || !icmp_pkt->data || icmp_pkt->size == 0)
        return $1 0;

    int8 type;
    int8 code;


    switch(icmp_pkt ->kind) {
        case echo:
            type = 8; 
            code = 0;
            break;

        case echo_reply:
            type = 0;
            code = 0;
            break;

        default:
            return $1 0;
            break;
    }

    int16 pkt_len = sizeof(struct s_icmp_raw) + icmp_pkt->size;
    if(pkt_len % 2 != 0)
        pkt_len++;

    struct s_icmp_raw* pkt = calloc((size_t)pkt_len, 1);
    if(!pkt)
        return $1 0;

    pkt->type_ = type;
    pkt->code_ = code;
    pkt->checksum_ = 0;

    memcpy(pkt->data, icmp_pkt->data, icmp_pkt->size);
    pkt->checksum_ = htons(checksum_calc_icmp((int8*)pkt, pkt_len));
    
    return (int8*)pkt;
}

void show_icmp(const char* ident_name, icmp* icmp_packet) {
    if(!icmp_packet)
        return;

    printf("(icmp *)%s = {\n", ident_name);
    printf("  Kind:\t %s\n  size:\t %u\n  data: ", (icmp_packet->kind == echo) ? "echo" : "echo reply", (unsigned)icmp_packet->size);
    if(icmp_packet->data)
        printhex(icmp_packet->data, icmp_packet->size, 0);

    printf("}\n");
}
