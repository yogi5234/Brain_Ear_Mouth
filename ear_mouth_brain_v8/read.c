#include<stdio.h>
#include "sync_read_write.c"

int main()
{
  FILE *fp_w /* , *fp_s , *fp_r */;
  char buf[1024];
  int b_read ;
  sync_r_w temp ;
  read_initlize(&temp,"write_file.txt","sync_file.txt");
  fp_w = fopen("write_file1.txt","w");
  while (1)
  {
    while(get_flag(&temp) != 49 );
    //fseek(temp.fp_r_w,0,SEEK_CUR);
    b_read = read_data(buf,1,1024,&temp);
    //fseek(temp.fp_r_w,0,SEEK_CUR);
    printf("b_read = %d\n",b_read); 
    fwrite(buf,1,b_read,fp_w);
    fflush(fp_w);
    set_flag(&temp,"0");
  }
}
