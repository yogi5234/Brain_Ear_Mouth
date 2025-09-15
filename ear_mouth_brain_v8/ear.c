#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/file.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include "sync_read_write.c"


int main(int argc , char *argv[])
{
  if(argc != 5)
  {
    printf("Give Port no and file name as command line arguments\n");
    exit(0);
  }
#define LISTENPORT atoi(argv[1])
#define brain_ear_write_file argv[2]
#define brain_ear_sync_file argv[3]
#define BUFLEN atoi(argv[4])
  int sockfd, len, n;
  char buffer[BUFLEN];
  char flag[1];
  struct sockaddr_in receiverAddr, senderAddr;

  if((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
  {
    perror("socket system call failed");
    exit(EXIT_FAILURE);
  }

  memset(&receiverAddr, 0, sizeof(receiverAddr));
  memset(&senderAddr, 0, sizeof(senderAddr));

  receiverAddr.sin_family = AF_INET;
  receiverAddr.sin_addr.s_addr = INADDR_ANY;
  receiverAddr.sin_port = htons(LISTENPORT);

  if(bind(sockfd, (const struct sockaddr *)&receiverAddr, sizeof(receiverAddr)) < 0)
  {
    perror("bind syscall failed");
    exit(EXIT_FAILURE);
  }
  len = sizeof(senderAddr);
//  FILE* fp ;
//  if ((fp = fopen(brain_ear_write_file, "wb+")) == NULL)
//  {
//    printf("some error while opening file for writing data. in ear\n");
//    exit(1);
//  }
  sync_r_w brain_ear_comm ;
  write_initlize(&brain_ear_comm,brain_ear_write_file,brain_ear_sync_file);
  while(1) 
  {
    printf("In ear\n");
    n = recvfrom(sockfd, (char *)buffer, BUFLEN, MSG_WAITALL, (struct sockaddr *) &senderAddr, &len);
    buffer[n] = '\0';
    printf("data received: %s\n",buffer);
    //fwrite(buffer,1,strlen((const char *)&buffer), fp);
    //strlen needs to be changed
    //fwrite((void *)buffer,1,strlen((const char *)&buffer),fp);
    while(get_flag(&brain_ear_comm) != 48);
    write_data(buffer,1,n,&brain_ear_comm);
    //sleep(10);
    set_flag(&brain_ear_comm,"1");
  }
  return 0;
}
