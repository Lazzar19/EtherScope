
#include "../includes/main.h"

ip* make_ip(const int8 src[], const int8 dst[], int16 id_, types kind, int16* cnt_ptr) {

    ip* pkt;
    int16 id;
    int16 size;

    if(!kind | !src | !dst)
        return (ip*) 0;

    if(id_)
        id = id_;
    else 
        id = *cnt_ptr++;

    size = sizeof(struct s_ip);
    pkt = (ip*) malloc($i size);
    assert(pkt);

    zero($1 pkt, size);
    

    pkt->kind = kind;
    pkt->id = id;

    for(int i = 0; i < 4; i++){
        pkt->src_addr[i] = src[i];
        pkt->dst_addr[i] = dst[i];
    }

    if(!pkt->dst_addr) {
        free(pkt);
        return (ip*)0;
    }
    

    return pkt;
}


void show_ip(const char* ident_name, ip* pkt) {

    if(!pkt)
        return;

    printf("(ip *)%s = {\n}", ident_name);

    printf("kind:\t 0x%.02hhx\n", (char)pkt->kind);
    printf("id:\t 0x%.02hhx\n", $i pkt->id);
    printf("src addr:\t %.2X:%.2X:%.2X:%.2X \n", pkt->src_addr[0], pkt->src_addr[1], pkt->src_addr[2], pkt->src_addr[3]);
    printf("dest addr:\t %.2X:%.2X:%.2X:%.2X\n", pkt->dst_addr[0], pkt->dst_addr[1], pkt->dst_addr[2], pkt->dst_addr[3]);
    printf("}\n");
}



int16 checksum_calc(int8* pkt, int16 packet_len) {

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
int8* eval_icmp(icmp* icmp_packet) {

    if(!icmp_packet || !icmp_packet->data)
        return $1 -1;

    int8 *ptr, *ret;
    int16 size;
    int16 check;
    struct s_icmp_raw raw_packet;
    struct s_icmp_raw* raw_ptr;

    switch(icmp_packet->kind) {

        case echo:
            raw_packet.type_ = 8; // that is a standard for icmp packets
            raw_packet.code_ = 0;
            break;

        case echo_reply:
            raw_packet.type_ = 0;
            raw_packet.code_ = 0;
            break;


        default:
            return $1 0;
            break;

    }

    raw_packet.checksum_ = 0; // at the beggining 0

    size = sizeof(struct s_icmp_raw) + icmp_packet->size;
    if(size % 2)
        size++;

    ptr = $1 malloc($i size);
    ret = ptr;
    assert(ptr);
    zero($1 ptr, size);

    copy(ptr, $1 &raw_packet, sizeof(struct s_icmp_raw)); // headers

    ptr += sizeof(struct s_icmp_raw); // move for headear len 
    copy(ptr, icmp_packet->data,  icmp_packet->size); // data
    
    check = checksum_calc(ret, size);
    raw_ptr = (struct s_icmp_raw *)ret;
    raw_ptr->checksum_ = htons(check); // host to network short

    return ret;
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


int main(int argc, char** argv) {

    srand(getpid());
    int16 rnd = (rand() % 50000);

    int16 size;
    int8* str;
    int8* raw;
    icmp* pkt;

    str = $1 malloc(5);
    assert(str);
    zero(str, $2 5);

    strncpy($c str, "hello", 5);

    pkt = make_icmp(echo, str, $2 5);
    assert(pkt);
    show_pkt(pkt);

    raw = eval_icmp(pkt); 
    assert(raw);
    size = sizeof(struct s_icmp_raw) + pkt->size;

    printhex(raw, size, 0);
    free(pkt->data);
    free(pkt);

    return 0;
}