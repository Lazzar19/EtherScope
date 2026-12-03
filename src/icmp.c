#include "../includes/icmp.h"

int16 checksum_calc(int8* pkt, int16 packet_len) {
    int16* ptr;
    int16 sum, carry, remaining_bytes;
    int32 word, acc = 0;

    for(ptr = (int16*)pkt, remaining_bytes = packet_len; remaining_bytes; remaining_bytes -= 2, ptr++) {
        word = *ptr;
        acc += word;
    }
    carry = ((acc & 0xffff0000) >> 16);
    sum = (acc & 0x0000ffff);

    return ntohs(~(sum + carry));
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
            raw_packet.type_ = 8;
            raw_packet.code_ = 0;
            break;

        case echo_reply:
            raw_packet.type_ = 0;
            raw_packet.code_ = 0;
            break;

        default:
            return $1 0;
    }

    raw_packet.checksum_ = 0;

    size = sizeof(struct s_icmp_raw) + icmp_packet->size;
    if(size % 2)
        size++;

    ptr = $1 malloc($i size);
    ret = ptr;
    assert(ptr);
    zero($1 ptr, size);

    copy(ptr, $1 &raw_packet, sizeof(struct s_icmp_raw));

    ptr += sizeof(struct s_icmp_raw);
    copy(ptr, icmp_packet->data, icmp_packet->size);

    check = checksum_calc(ret, size);
    raw_ptr = (struct s_icmp_raw *)ret;
    raw_ptr->checksum_ = htons(check);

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
