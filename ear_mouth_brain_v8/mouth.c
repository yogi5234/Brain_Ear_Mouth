#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include "sync_read_write.c"


int main(int argc , char *argv[])
{
  printf("In mouth\n");
  if(argc != 4)
  {
    printf("Give Port no and file name as command line arguments\n");
    exit(0);
  }
  #define REMOTEPORT atoi(argv[1])
  #define brain_mouth_write_file argv[2]
  #define brain_mouth_sync_file argv[3]
  #define BUFLEN atoi(argv[4])
  int sockfd;
  //char buffer[BUFLEN];
  char messageStr[BUFLEN] ;
  struct sockaddr_in   receiverAddr;
  if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
  {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  memset(&receiverAddr, 0, sizeof(receiverAddr));
  receiverAddr.sin_family = AF_INET;
  receiverAddr.sin_port = htons(REMOTEPORT);
  receiverAddr.sin_addr.s_addr = INADDR_ANY;	

  sync_r_w brain_mouth_comm ;
  read_initlize(&brain_mouth_comm,brain_mouth_write_file,brain_mouth_sync_file);
  while(1)
  {
    int b_read ;
    while(get_flag(&brain_mouth_comm) != 49);
    b_read = read_data(&messageStr,1,BUFLEN, &brain_mouth_comm);
    set_flag(&brain_mouth_comm,"0");
    if(b_read > 0)
    {
      sendto(sockfd, (const char *)&messageStr, strlen((const char *)&messageStr), 0, (const struct sockaddr *) &receiverAddr, sizeof(receiverAddr));
   //   printf("message sent\n");
    }
  }
  close(sockfd);
  return 0;
}

