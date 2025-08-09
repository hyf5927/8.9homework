#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>

typedef struct MParam
{
uint8_t row;
uint8_t column;
float **data;
}*Matrix;//Matrix作为指向这个结构体的指针名


//创建矩阵
//传入矩阵的行数、列数
//返回得到的Matrix类型的矩阵
Matrix CreatMatrix(uint8_t row, uint8_t column){

    Matrix matrix=(Matrix)malloc(sizeof(struct MParam));//给matrix分配动态内存
    if(!matrix) return NULL;//如分配失败返回NULL

    matrix->row=row;
    matrix->column=column;
    matrix->data=(float **)malloc(row * sizeof(float*));
    //给matrix->data分配所有行指针所需的总内存
    if(!matrix->data){
        free(matrix);
        return NULL;
    }//如分配失败释放内存

    int i;
    for(i=0;i<row;i++){
        matrix->data[i]=(float *)malloc(column * sizeof(float));
        //分配每行的数据内存
            if(!matrix->data[i]){
                int j;
                for(j=0;j<i;j++)  free(matrix->data[j]);
                free(matrix->data);
                free(matrix);
                return NULL;
            }//如分配失败释放内存
    }

    return matrix;//返回创建好的矩阵matrix
}


//转置矩阵
//传入原矩阵
//返回转置后的矩阵
Matrix TransMatrix(Matrix matrix){
    if(!matrix)  return NULL;//判断原矩阵动态内存是否为空

    Matrix tranmatrix=CreatMatrix(matrix->column, matrix->row);
    //创建新矩阵，新矩阵的行数为原矩阵的列数，新矩阵的列数为原矩阵的行数
    if(!tranmatrix)  return NULL;
    
    int i,j;
    for(i=0;i<matrix->column;i++){
        for(j=0;j<matrix->row;j++){
            tranmatrix->data[i][j]=matrix->data[j][i];
        }
    }//将原矩阵每个元素行列转置传入新矩阵

    return tranmatrix;//返回转置后的矩阵
}


//矩阵相乘
//传入两个Matrix类型的矩阵
//返回这两个矩阵相乘的结果
Matrix MulMatrix(Matrix m1, Matrix m2){
    if(!m1 || !m2 || m1->column!=m2->row)  return NULL;
    //判断相乘的两个矩阵动态内存是否为空
    //判断第一个矩阵的列数是否与第二个矩阵的行数相等

    Matrix result=CreatMatrix(m1->row , m2->column);//创建结果矩阵
    if(!result)  return NULL;

    int i,j,k;
    for(i=0; i<m1->row; i++){
        for(j=0; j<m2->column; j++){
            result->data[i][j]=0;//先令result的第i行第j列上的元素为0

            for(k=0; k<m1->column; k++){
                result->data[i][j] += m1->data[i][k] * m2->data[k][j];
                //result的第i行第j列上的元素=第一个矩阵第i行上每个元素与第二个矩阵第j列每个元素对应相乘的和
            }

        }
    }

        return result;//返回相乘后得到的结果矩阵

}


//释放矩阵
//传入Matrix类型的矩阵
void FreeMatrix(Matrix matrix){
    if(!matrix)  return ;
    int i;
    for(i=0; i<matrix->row; i++){
        free(matrix->data[i]);//释放matrix->data[]
    }
    free(matrix->data);//释放matrix->data
    free(matrix);//释放matrix
}


int main(){
    uint8_t row, colmn;//原矩阵的行数、列数
    printf("请输入矩阵的行数和列数\n");
    scanf("%hhu %hhu", &row, &colmn);

    Matrix matrix=CreatMatrix(row, colmn);//创建矩阵

    if(!matrix) {
        printf("矩阵创建失败");
        return 1;
    }//判断矩阵是否创建成功

    int i,j;
    printf("请输入矩阵的元素\n(按行输入)\n");
    for(i=0; i<matrix->row; i++){
        for(j=0; j<matrix->column; j++){
            scanf("%f", &matrix->data[i][j]);
        }
    }//写入矩阵元素

    Matrix tranmatrix=TransMatrix(matrix);
    //求转置矩阵

    Matrix result=MulMatrix(matrix , tranmatrix);
    //求原矩阵和转置矩阵的乘积

    printf("矩阵与其转置矩阵的乘积为：\n");
   for(i=0; i<result->row; i++){
        for(j=0; j<result->column; j++){
            printf("%.1f ", result->data[i][j]);
        }
        printf("\n");
    }//输出结果

    FreeMatrix(matrix);
    FreeMatrix(tranmatrix);
    FreeMatrix(result);
    //释放所有创建的矩阵

    return 0;
}