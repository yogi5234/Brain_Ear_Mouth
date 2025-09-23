#include<sys/types.h>
#include<sys/file.h>
#include<unistd.h>
#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#include<string.h>
#include<my_typedefs.h>

#define min(x,y) x < y : x ? y

#define max_line_len 1024 //defines maxximum length of line in config.txt
#define config_seperator " " // define seperator in the config.txt
#define ui_args 3 // define number of arguments on line of ear
#define ear_args 4 // define number of arguments on line of ear
#define mouth_args 4 // define number of arguments on line of ear
                     
//ui params
#define brain_ui_write_file ui_params[0]
#define brain_ui_sync_file ui_params[1]
#define address_file ui_params[2]
//ear params
#define ear_port ear_params[0]
#define brain_ear_write_file ear_params[1]
#define brain_ear_sync_file ear_params[2]
#define ear_receive_limit ear_params[3]

//mouth params
#define mouth_port mouth_params[0]
#define brain_mouth_write_file mouth_params[1]
#define brain_mouth_sync_file mouth_params[2]
#define mouth_send_limit mouth_params[3]

//ear_handle
#define CONNECTION_REQUEST 1
#define CONNECTION_RESPONSE 2
#define ACK_ASK 3
#define PACKET 5
#define header_len 8
#define b_e_msg_len 2

//mouth handle
#define conn_resp_len 12

//receive handler
#define b_e_req_len 8
//send handler
#define b_e_resp_len 12

#define address_len 4

#define BUFLEN 128 
#define config_file "config.txt"

#include "sync_read_write.c"
#include "split_line" // contains split_line function (required for breaking the string)

u32 ADDRESS = 0x7F000001

int main(int argc , x8 * argv[])
{

  x8 line[max_line_len]; // used to store line read from config.txt
  x8 *ui_params[ui_args] , *ear_params[ear_args], *mouth_params[mouth_args] ;
  FILE * fp_config = fopen(config_file,"r");

  fgets(line,max_line_len,fp_config);
  line[strcspn(line,"\n")] = '\0';
  split_line(line,ui_params,ui_args); // reading ui configuration argumnets
  pid_t pid_ui = fork() ; // creating child process for ui
  if (pid_ui < 0)
  {
    printf("Error calling fork() for ui\n");
    perror("see the errno\n");
    return 0;
  }
  else if ( pid_ui == 0)
  {
    int re ;
    x8 *ui_program = "./ear"; // name of the executable of ui  
    x8 *args[5]; // array to hold arguments to pass to exec system call 

    args[0]= ui_program;
    args[1]= brain_ui_write_file; // it will hold brain_ui_write_file 
    args[2]= brain_ui_sync_file; // it will hold brain_ui_sync_file 
    args[3]= address_file; // it will hold address_file 
    args[4]= NULL;
    re = execv(ui_program, (x8 **) args); // creating ui
    if(re == -1)
    {
      printf("Error in running %s \n",ui_program);
      perror("see the errno\n");
      return 0;
    }
  }
  fgets(line,max_line_len,fp_config);
  line[strcspn(line,"\n")] = '\0';
  split_line(line,ear_params,ear_args); // reading ear configuration argumnets
  pid_t pid_ear = fork() ; // creating child process for ear
  if (pid_ear < 0)
  {
    printf("Error calling fork() for ear\n");
    perror("see the errno\n");
    return 0;
  }
  else if ( pid_ear == 0)
  {
    int re ;
    x8 *ear_program = "./ear"; // name of the executable of ear  
    x8 *args[6]; // array to hold arguments to pass to exec system call 

    args[0]= ear_program;
    args[1]= ear_port; // it will hold ear_port
    args[2]= brain_ear_write_file; // it will hold brain_ear_write_file 
    args[3]= brain_ear_sync_file; // it will hold brain_ear_sync_file 
    args[4]= ear_receive_limit; // it will hold ear_receive_limit 
    args[5]= NULL;
    re = execv(ear_program, (x8 **) args); // creating ear
    if(re == -1)
    {
      printf("Error in running %s \n",ear_program);
      perror("see the errno\n");
      return 0;
    }
  }
  fgets(line,max_line_len,fp_config);
  line[strcspn(line,"\n")] = '\0';
  split_line(line,mouth_params,mouth_args); // reading mouth configuration argumnets
  pid_t pid_mouth = fork() ; // creating child process for mouth
  if (pid_mouth < 0)
  {
    printf("Error calling fork() for mouth\n");
    perror("see the errno\n");
    return 0;
  }
  else if ( pid_mouth == 0)
  {
    int re ;
    x8 *mouth_program = "./ear"; // name of the executable of mouth  
    x8 *args[6]; // array to hold arguments to pass to exec system call 

    args[0]= mouth_program;
    args[1]= mouth_port; // it will hold mouth_port
    args[2]= brain_mouth_write_file; // it will hold brain_mouth_write_file 
    args[3]= brain_mouth_sync_file; // it will hold brain_mouth_sync_file 
    args[4]= mouth_send_limit;// it will hold mouth_send_limit 
    args[5]= NULL;
    re = execv(mouth_program, (x8 **) args); // creating mouth
    if(re == -1)
    {
      printf("Error in running %s \n",mouth_program);
      perror("see the errno\n");
      return 0;
    }

  }
  sync_r_w b_e_sync ;//brain_ear_sync
  read_initlize(&b_e_sync,brain_ear_write_file,brain_ear_sync_file);
  sync_r_w b_m_sync;//brain_mouth_sync
  write_initlize(&b_m_sync,brain_mouth_write_file,brain_mouth_sync_file);
  sync_r_w b_ui_sync;//b_ui_sync
  read_initlize(&b_ui_sync,brain_ui_write_file,brain_ui_sync_file);
  sync_r_w b_cr_r_sync ;//brain communication receiver read sync
  read_initlize(&b_cr_r_sync,brain_b_cr_r_write_file,brain_b_cr_r_sync_file);
  sync_r_w b_cr_w_sync; // brain communication receiver write sync 
  write_initlize(&b_cr_w_sync,brain_b_cr_w_write_file,brain_b_cr_w_sync_file);
  sync_r_w b_cs_r_sync; // brain communication send read sync
  read_initlize(&b_cs_r_sync,brain_b_cs_r_write_file,brain_b_cs_r_sync_file);
  sync_r_w b_cs_w_sync; // brain communication send write sync
  write_initlize(&b_cs_w_sync,brain_b_cs_w_write_file,brain_b_cs_w_sync_file);
  if(get_flag(&b_e_sync) == 49) // if something is written by the ear
  {
    u16 b_e_message_len ;
    #define b_e_flag ntohs(b_e_message[0]) 
    #define b_e_addr ntohl((*(u32*)&b_e_message[1]))
    #define b_e_port ntohs((*(u16*)&b_e_message[5])) 
    #define b_e_msg_id ntohs(b_e_message[7])
     
    read_data(&b_e_message_len,b_e_msg_len,1,&b_e_sync); // getting length of message
    x8 b_e_message[b_e_message_len]; // array to store data writtrn by ear
    read_data(&b_e_message,b_e_message_len,1,&b_e_sync) ; //getting data written by ear
    set_flag(&b_e_sync,"0");
    if((b_e_flag == CONNECTION_REQUEST) || (b_e_flag == CONNECTION_RESPONSE))  
    {
      if(b_e_flag == CONNECTION_REQUEST)
      {
        #define b_e_send_limit ntohl((*(u16*)&b_e_message[header_len + 0]))
        #define b_e_recv_limit ntohl((*(u16*)&b_e_message[header_len + 2]))
        #define b_e_file_size ntohl((*(u32*)&b_e_message[header_len + 4])) 
        //start communication receive handler
        pid_t pid_communication_recevier = fork() ; // creating child process for communication receiver 
        if (pid_communication_recevier < 0)
        {
          printf("Error calling fork() for communication receiver\n");
          perror("see the errno\n");
          return 0;
        }
        else if ( pid_communication_recevier == 0)
        {
          int re ;
          x8 *comm_receiver_program = "./comm_receiver"; 
          x8 *args[3]; // array to hold arguments to pass to exec system call 

          args[0]= comm_receiver_program;
          args[1]= (b_e_message + header_len); // passing the brain_ear data to comm_recevier
          args[2]= NULL;
          re = execv(comm_receiver_program, (x8 **) args); // creating comm_recevier 
          if(re == -1)
          {
            printf("Error in running %s \n",comm_receiver_program);
            perror("see the errno\n");
            return 0;
          }

        }
        u16 b_m_send_limit = min((atoi(ear_receive_limit)),b_e_send_limit);
        u16 b_m_receive_limit = min((atoi(mouth_send_limit)),b_e_recv_limit);
        u8 message_id = 1;
        u8 msg_type = CONNECTION_RESPONSE ;
        u8 b_m_conn_resp[conn_resp_len];
        memcpy(b_m_conn_resp,&msg_type,1);
        memcpy(b_m_conn_resp +1,&ADDRESS,address_len);
        memcpy(b_m_conn_resp + 5&mouth_port,2);
        memcpy(b_m_conn_resp + 7,&message_id,1);
        memcpy(b_m_conn_resp + 8,&b_m_send_limit,2);
        memcpy(b_m_conn_resp + 10,&b_m_receive_limit,2);
        while(get_flag(&b_m_sync) != 48 );
        write_data(b_m_conn_resp,1,conn_resp_len,&b_m_sync);
        set_flag(&b_m_sync,"1");
      }
      else if(b_e_flag == CONNECTION_RESPONSE)
      {
        //start communication send handler
        pid_t pid_communication_send = fork() ; // creating child process for comm_send 
        if (pid_communication_send < 0)
        {
          printf("Error calling fork() for communication receiver\n");
          perror("see the errno\n");
          return 0;
        }
        else if ( pid_communication_send == 0)
        {
          int re ;
          x8 *comm_send_program = "./comm_send"; 
          x8 *args[8]; // array to hold arguments to pass to exec system call 

          args[0] = comm_send_program;
          args[1] = get_file_name(b_e_msg_id);
          args[2] = (b_e_message + header_len); // passing the brain_ear data to comm_send
          args[3] = brain_b_cs_r_write_file;
          args[4] = brain_b_cs_r_sync_file;
          args[5] = brain_b_cs_w_write_file;
          args[6] = brain_b_cs_w_sync_file;
          args[7]= NULL;
          re = execv(comm_send_program, (x8 **) args); 
          if(re == -1)
          {
            printf("Error in running %s \n",comm_send_program);
            perror("see the errno\n");
            return 0;
          }

        }
      }
    }
    else if((b_e_flag == ACK_ASK) || (b_e_flag == PACKET))
    {
      //send to communication receive handler
    }
  }
  return 0 ;
}
