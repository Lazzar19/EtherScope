#include "../includes/ip.h"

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
    pkt->data = (icmp*)0;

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

    if(pkt->data)
        show_icmp("pkt->data", pkt->data);

}

int8* eval_ip(ip* ip_pkt) {

    if(!ip_pkt)
        return $1 0;

    struct s_ip_raw rawpkt;
    struct s_ip_raw* rawptr;
    int16 checksum;
    int16 size;
    int8 *p, *ret;
    int protocol = 0;
    int16 total_len;

    switch(ip_pkt->kind) {

        case icmp_type:
            protocol = 1;
            break;
        
        default:
            return $1 0;
            break;
    }

    rawpkt.checksum = 0;
    rawpkt.dscp = 0;
    rawpkt.ecn = 0;
    rawpkt.flags = 0;
    rawpkt.id = htons(ip_pkt->id);
    rawpkt.ihl = sizeof(struct s_ip_raw) / 4; // ip header len, size in 32bit words not bytes
    
    if(ip_pkt->data) {
        total_len = sizeof(struct s_ip_raw) + sizeof(struct s_icmp_raw) + ip_pkt->data->size;
        rawpkt.total_length = htons(total_len);
    } else 
        rawpkt.total_length = sizeof(struct s_ip_raw) / 4; // just ip header len 
        

    rawpkt.fragment_offset = 0;
    rawpkt.protocol = protocol;
    memcpy(rawpkt.src_addr, ip_pkt->src_addr, sizeof rawpkt.src_addr);
    memcpy(rawpkt.dst_addr, ip_pkt->dst_addr, sizeof rawpkt.dst_addr);

    rawpkt.ttl = 250; // standard 
    rawpkt.version = 4; // IPv4

}

