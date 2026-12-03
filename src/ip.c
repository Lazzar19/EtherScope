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
