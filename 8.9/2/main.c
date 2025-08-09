#include<stdio.h>
#include<string.h>

typedef union{
    float f;
    unsigned short s[2];

}FloatUnion;//定义联合体，将32位的float拆成高16位和低16分别存在s[0]和s[1]里
int main(){
    float a1=59.622f,b1=92.6327f;
    char arr[4];
    FloatUnion u1, u2, u1_ext, u2_ext;
    u1.f=a1; u2.f=b1;

    memcpy(arr, u1.s+1, 2);//将第一个数的高16位存入数组的前两个元素arr[0],arr[1]
    memcpy(arr+2, u2.s+1, 2);//将第二个数的高16位存入数组的后两个元素arr[3],arr[4]

    float a2, b2;//定义变量存放转化后的浮点数
    u1_ext.s[1]=*(unsigned short*)arr;//提取arr[0],arr[1]存入中间数组的s[1]
    u1_ext.s[0]=0;//将s[0]补全为0
    a2=u1_ext.f;//将补全后的u1_ext.f传给a2

    u2_ext.s[1]=*(unsigned short *)(arr+2);
    u2_ext.s[0]=0;
    b2=u2_ext.f;
    
  

    printf("转化后的数字是:a=%f \n b=%f\n",a2, b2);

    return 0;
}