#include<stdio.h>
#include "sync_read_write.c"

int main()
{
  FILE  *fp_r ;
  sync_r_w temp ;
  char buf[1024];
  int b_read ;
  write_initlize(&temp,"write_file.txt","sync_file.txt");
  fp_r = fopen("read_file.txt","r");
  b_read = fread((void *)buf,1,1024,fp_r);  
  while ( b_read != 0 )
  {
    while(get_flag(&temp) != 48 );
    write_data(buf,1,b_read,&temp);
    //fflush(temp.fp_r_w);
    b_read = fread((void *)buf,1,1024,fp_r);  
    set_flag(&temp,"1");
  }
}
