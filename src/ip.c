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

int16 checksum_calc_ip(int8* header, int16 header_len) {
    unsigned long sum = 0;
    int16 offset;

    for (offset = 0; offset + 1 < header_len; offset += 2)
        sum += ((unsigned long)header[offset] << 8) | header[offset + 1];

    if (offset < header_len)
        sum += (unsigned long)header[offset] << 8;

    while (sum >> 16)
        sum = (sum & 0xffffUL) + (sum >> 16);

    return (int16)(~sum & 0xffffUL);
}

int8* eval_ip(ip* ip_pkt) {

    struct s_ip_raw* rawpkt;
    int8* icmp_bytes = NULL;
    size_t ip_header_len = sizeof(struct s_ip_raw);
    size_t icmp_len = 0;
    size_t total_len;
   

    if(!ip_pkt)
        return $1 0;
    int protocol = 0;

    switch(ip_pkt->kind) {

        case icmp_type:
            protocol = 1;
            break;
        
        default:
            return $1 0;
            break;
    }
    
    if(ip_pkt->data) {
        icmp_len = sizeof(struct s_icmp_raw) + (size_t)ip_pkt->data->size;
        if(icmp_len > 65535U - ip_header_len)
            return $1 0;

        icmp_bytes = eval_icmp(ip_pkt->data);
        if(!icmp_bytes)
            return $1 0;
    }
   
    if(ip_pkt->data) {
        total_len = sizeof(struct s_ip_raw) + sizeof(struct s_icmp_raw) + ip_pkt->data->size; // ip header + icmp header + sizeof data
        rawpkt = calloc((size_t)total_len, 1);
        if(!rawpkt) {
            free(icmp_bytes);
            return $1 0;
        }

        rawpkt->total_length = htons(total_len);
    } else  {

        total_len = sizeof(struct s_ip_raw);
        rawpkt = calloc((size_t)total_len, 1);
        
        if(!rawpkt)
            return $1 0;
        
        rawpkt->total_length = htons((int16)total_len); // just ip header len 
    }

    if(!rawpkt)
        return $1 0;

    
    ((int8*)rawpkt)[0] = 0x45;
    rawpkt->dscp = 0;
    rawpkt->ecn = 0;
    rawpkt->flags = 0;
    rawpkt->id = htons(ip_pkt->id);
    rawpkt->ttl = 250;
    rawpkt->protocol = (int8)protocol;
    rawpkt->checksum = 0;
    memcpy(rawpkt->src_addr, ip_pkt->src_addr, sizeof rawpkt->src_addr);
    memcpy(rawpkt->dst_addr, ip_pkt->dst_addr, sizeof rawpkt->dst_addr);

    if (icmp_bytes) {
        memcpy((int8*)rawpkt + ip_header_len, icmp_bytes, icmp_len); // data part 
        free(icmp_bytes);
    }

    rawpkt->checksum = htons(checksum_calc_ip((int8*)rawpkt, (int16)ip_header_len));
    return (int8*)rawpkt;
}

