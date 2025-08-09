#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//qsort所需的比较函数
int com(const void *a, const void *b){
    float num1 =*(const float *)a;
    float num2 =*(const float *)b;
    //将 a,b转化为浮点类型的指针

    if(num1 < num2)  return 1;
    if(num1 > num2)  return -1;
    if(num1 == num2)  return 0;
}

int main(){ 

    float *num=NULL;//储存输入的浮点数
    int count=0;//count用于记录输入的数量
    float temp;//临时储存每次输入的值

    printf("请输入float类型的数据:\n(输入结束请输入字母m)\n");

     while(scanf ("%f",&temp)==1){
      //一个一个数读入循环

        //动态扩容内存
        //每次循环一次执行一次增加一个元素的空间
        float *new_num=(float *)realloc(num , (count+1) * sizeof(float));
        if(! new_num){
            free(num);
            return 1;
        }

        num = new_num;//将新增加空间的数组赋给原num
        num[count] = temp;//存入新数据

        count++;//计次
       
    }

    qsort(num, count, sizeof(float), com);//使用qsort排序

    int i;
    for(i=count-1; i>=0; i--){
        printf("%.2f ", num[i]);
    }//升序输出结果

    printf("\n");

    free(num);

    return 0;
}