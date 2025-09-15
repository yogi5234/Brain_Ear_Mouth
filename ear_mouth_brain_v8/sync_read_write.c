#include<stdio.h>

typedef struct 
{
  FILE *fp_r_w ;
  FILE *fp_s ;
}sync_r_w;
// it expects address of object of type struct sync_r_w,path of the file to f1(read/write) , mode of the f1 ,path of file to sync  
// it will open the file r_w_path in mode provided 
void initlize(sync_r_w *sync_struct,char *r_w_path, char *mode, char *s_path)
{
  sync_struct->fp_r_w = fopen(r_w_path,mode);
  sync_struct->fp_s = fopen(s_path,"rb+");
  return ;
}

// it expects address of object of type struct sync_r_w,path of the file to read , path of file to sync  
void read_initlize(sync_r_w *sync_struct,char *r_path,char *s_path)
{
  initlize(sync_struct,r_path,"r",s_path);
  return ;
}

// it expects address of object of type struct sync_r_w,path of the file to write , path of file to sync  
void write_initlize(sync_r_w *sync_struct,char *w_path,char *s_path)
{
  initlize(sync_struct,w_path,"w",s_path);
  return ;
}

//retrives and returns sync flag from the sync_struct
char get_flag(sync_r_w *sync_struct)
{
  char flag[1] ;
  fread(flag,1,1,sync_struct->fp_s) ;
  fseek(sync_struct->fp_s,0,SEEK_SET);
  return (char)flag[0];
}

//sets the given flag in sync_struct sync_file;
void set_flag(sync_r_w *sync_struct,char *flag)
{
  fwrite(flag,1,1,sync_struct->fp_s) ;
  fseek(sync_struct->fp_s,0,SEEK_SET);
  fflush(sync_struct->fp_s);
  return;
}

int read_data(char *buffer,size_t size,size_t nmemb,sync_r_w *sync_struct)
{
  size_t b_read = fread(buffer,size,nmemb,sync_struct->fp_r_w);
  fseek(sync_struct->fp_r_w,0,SEEK_CUR);
  return b_read;
}

int write_data(char *buffer,size_t size,size_t nmemb,sync_r_w *sync_struct)
{
  size_t b_read = fwrite(buffer,size,nmemb,sync_struct->fp_r_w);
  fflush(sync_struct->fp_r_w);
  return b_read;
}

//int main()
//{
//  sync_r_w temp ;
//  write_initlize(&temp,"struct_r_file","struct_s_file");
//  fwrite("hellw",1,5,temp.fp_r_w);
//  printf("flag : %c\n",get_flag(&temp));
//  set_flag(&temp,"1");
//  printf("flag : %c\n",get_flag(&temp));
//  set_flag(&temp,"2");
//  printf("flag : %c\n",get_flag(&temp));
//  return 0;
//}
