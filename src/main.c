
#include "../includes/main.h"
#include "../includes/ip.h"
#include "../includes/icmp.h"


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