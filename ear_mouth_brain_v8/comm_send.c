#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/file.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <my_typedefs.h>
#include "sync_read_write.c"

#define file_name argv[1]
#define send_limit (*(u32*)&argv[2])
#define recv_limit (*(u32*)&argv[2]+4)
#define brain_write_file argv[3] // write data to for brain to read 
#define brain_write_sync_file argv[4]  
#define brain_read_file argv[5] // read data written by brain 
#define brain_read_sync_file argv[6]  
#define header_len 8
#define ceil_div(a,b) ((a+b-1)/b)
#define s_no_len 2
#define max_acks (recv_limit - header_len - s_no_len)
#define ds_size ceil_div(max_acks,8)
#define max_segments ceil_div(file_size,max_acks)

x32 main(x32 argc , x8 *argv[])
{
  if(argc != 7)
  {
    printf("Send and receive limit are not provided\n");
    exit(0);
  }
  u32 file_size = get_file_size(file_name);
  sync_r_w w_sync , r_sync;
  write_initlize(&w_sync,brain_write_file,brain_write_sync_file);
  read_initlize(&r_sync,brain_read_file,brain_read_sync_file);
  u64 message_acks[ds_size];
  u16 segments_sent = 0 ;
  bool is_ack = true ;
  while(segments_sent != max_segments)
  {
    if(get_flag(&r_sync) == 49)  
    {
      #define ack_info_len (2+ds_size*8)
      u8 ack_info[ack_info_len] ;
      #define current_b_no (*(u64*)&ack_info[(i*8+2)])
      #define pkt_no ntohs((*(u16*)&ack_info[0]))
      read_data(&ack_info,(ack_info_len),1,&r_sync);
      set_flag(&r_sync,"0");
      if (pkt_no == segments_sent) 
      {
        int i = 0 ;
        u64 complete_check = ~0ULL;
        while(i != ds_size)
        {
          message_acks[i] = message_acks[i] | current_b_no;
          complete_check = complete_check & current_b_no;
          i++;
        }
        if(complete_check == ~0ULL)
        {
          segments_sent++;
        }
        is_ack = true;
      }
      if(is_ack)
      {
        
      }
    }
  }
  return 0;
}
