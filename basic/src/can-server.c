#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <linux/can.h>
#include <sys/ioctl.h>
#include <net/if.h>

#include "can-types.h"

#define LOGI(s)      printf( s "\n")

enum can_id_types {
    STANDARD = 1,
    EXTENDED
};


/**
 * @brief Check the frame format flag of canid_t.
 * 
 * frame format flag (0 = standard 11 bit, 1 = extended 29 bit)
 * 
 * @param can_id 
 * @return true 
 * @return false 
 */
bool is_extended(canid_t can_id)
{
    return can_id & CAN_EFF_FLAG;
}


int get_can_id(canid_t can_id, enum can_id_types type)
{
    if (type == EXTENDED)
    {
        return can_id & ((1 << CAN_EFF_ID_BITS) - 1);
    }

    return can_id & ((1 << CAN_SFF_ID_BITS) - 1);
}

void print_can_frame(struct can_frame * frame)
{
    canid_t can_id = 0;
    if (frame->can_id & CAN_EFF_FLAG)
    {
        can_id = get_can_id(frame->can_id, EXTENDED);
    }
    else
    {
        can_id = get_can_id(frame->can_id, STANDARD);
    }

    printf("CAN Frame: %X # ", can_id);

    for (int i=0; i < frame->can_dlc; i++)
    {
        printf("%X ", frame->data[i]);
    }

    puts("");
}


int main(void)
{
    int s = 0, nbytes = 0;
    struct sockaddr_can addr;
    struct ifreq ifr;

    s = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if(s == CAN_FAILURE) {
        
        perror("socket");
        close(s);

        return 1;
    }

    strcpy(ifr.ifr_name, "vcan0");
    ioctl(s, SIOCGIFINDEX, &ifr);

    addr.can_family = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;

    bind(s, (struct sockaddr *)&addr, sizeof(addr));

    LOGI("Socket binded successfully");

    struct can_frame frame;
    LOGI("Reading frame...");
    for(int i=0; i < 1000; i++)
    {   
        nbytes = read(s, &frame, sizeof(struct can_frame));
        LOGI("Frame received!");

        if (nbytes < 0) {
                perror("can raw socket read");
                return 1;
        }

        /* paranoid check ... */
        if (nbytes < sizeof(struct can_frame)) {
                fprintf(stderr, "read: incomplete CAN frame\n");
                return 1;
        }

       print_can_frame(&frame);
    }
    
    close(s);

    return 0;
}
