#include <stdio.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{   
    int bits = 12;
    char *ip = "132.89.39.0";
    struct in_addr addr;
    uint32_t network, netmask, last_addr;
    uint32_t total_hosts;

    inet_aton(ip, &addr);
    printf("Starting IP:\t%s\n", inet_ntoa(addr));

    netmask = (0xFFFFFFFFUL << (32 - bits)) & 0xFFFFFFFFUL;
    netmask = htonl(netmask);
    struct in_addr netmask_addr;
    netmask_addr.s_addr = netmask;
    printf("Netmask:\t%s\n", inet_ntoa(netmask_addr));

    network = addr.s_addr & netmask;
    struct in_addr network_addr;
    network_addr.s_addr = network;
    printf("Network:\t%s\n", inet_ntoa(network_addr));

    total_hosts = ntohl(netmask) - 2; // Subtracting network and broadcast addresses
    printf("Total usable hosts:\t%d\n", total_hosts);
    return 0;
}