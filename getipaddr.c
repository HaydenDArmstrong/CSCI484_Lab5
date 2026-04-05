#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>

/*

//https://beej.us/guide/bgnet/html/#getaddrinfoprepare-to-launch - guiding code


int getaddrinfo(const char *node,   // e.g. "www.example.com" or IP
                const char *service,  // e.g. "http" or port number
                const struct addrinfo *hints,
                struct addrinfo **res);

 //four input parameters for getaddrinfo:
//node - the IP address or web link
//service - the port or HTTP
// hints pointer which will receive an address to point to
//results "pointer to pointer" which will receive pointer to point to

what do we need in struct addrinfo?

Flags
family type (are we gonna use IPv4 or IPV6?)
socket type  UDP. TCP?
we need this because there may be returns for the same address multiple times, for TCP and for UDP
protocol (usually implied by socket type)
sizeof struct that ai_addr will pint to. IPV4 and IPv6 take up different byte szes
ai_addr pointer whch holds address to struct sockaddr
the full hostname

linked list leading to next node

struct addrinfo {
        int ai_flags;
        int ai_family;
        int ai_socktype
        int ai_protocol;
        int ai_addrlength;
        struct sockaddr *ai_addr;
        char *ai_canonname;

        struct addrinfo *ai_next;

    }

*/

int main(int argc, char *argv[])
{

    // we expect argument "./showip hostname"
    // argc = 2

    if (argc != 2)
    {
        printf("argument count exceeded. expected: ./showip hostname");
        return 1;
    }

    // we wll have addrinfo struct with variables hints, *res *p
    //hints is an instance of addrinfo struct.
    //*res is pointer to the results
    //  *p is pointer that walks the linkedlist
    // status integer that holds return value
    // ipstring char array  which holds the string of ip address.
    struct addrinfo hints, *res, *p;
    int returnStatus;
    char ipstr[INET6_ADDRSTRLEN];
    // why INET6_ADDRSTRLEN? its a constant defined as 46, bigger than any possible ipv6 string

    memset(&hints, 0, sizeof hints);
    // at the address of hints, set every bite to zero for the size of the struct
    // clear out garbage

    hints.ai_family = AF_UNSPEC;     // unspecified family type, could be ipv4 or ipv6
    hints.ai_socktype = SOCK_STREAM; // look for TCP stream

    returnStatus = getaddrinfo(argv[1], NULL, &hints, &res);
    // getaddrinfo(hostname node, port is NULL since it does not matter, send in address of hints, addres of res);
    if ((returnStatus != 0)) // iimproper return
    {
        printf("getaddrinfo did not return.");
        return 2;
    }

    printf("Ip Addresses for %s:\n", argv[1]);

    int ipCount = 0;

    for (p = res; p != NULL; p = p->ai_next)
    {
        // linked list. start at first node, as long as pointer address is not NUll, move to next node
        void *addr;               // can hold either type struct in_addr * or struct in6_addr *
        char *ipversion;          // label for ip version
        struct sockaddr_in *ipv4; // if current node is ipv4, we store here
        struct sockaddr_in6 *ipv6;

        if (p->ai_family == AF_INET)
        {                                            // if in addrinfo we find that the address is ipv4
            ipv4 = (struct sockaddr_in *)p->ai_addr; // seet ipv4 pointer to the same address ai_addr points to
            addr = &(ipv4->sin_addr);
            ipversion = "IPv4";
        }
        else
        { // ipv6
            ipv6 = (struct sockaddr_in6 *)p->ai_addr;
            addr = &(ipv6->sin6_addr);
            ipversion = "IPv6";
        }
        ipCount++;
        // ip to string inet_ntop(family, address, buffer, sizeofbuffer)
        inet_ntop(p->ai_family, addr, ipstr, sizeof(ipstr));
        printf("  %s: %s (%d bytes)\n", ipversion, ipstr, p->ai_addrlen);
    }
    if (ipCount == 0)
    {
        printf("No address found @ %s\n", argv[1]);
    }

    freeaddrinfo(res);
    // free addr info that getaddrinfo uses
    return 0;
}
