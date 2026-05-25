import numpy as np

#生成数组
a = np.array([2,6,5,2,3])
b = np.array([2,4,3,9,1])
print("a=",a)
print("b=",b)

#数组运算
add = a + b
print("逐元相加：",add)
sub = a - b
print("逐元相减：",sub)
mul = a * b
print("逐元相乘：",mul)
div = a / b
print("逐元相除：",div)

print("a**2=",a**2)
print("sin(a)=",np.sin(a))

#数组元素访问
print("a[1]=",a[1])     #访问单个
print("a[1:4]=",a[1:4])     #切片访问

#矩阵转置
A = np.array([[1,2,3],
              [4,5,6],
              [7,8,9]])
print("A为\n",A)
A_T = A.T
print("A_T为\n",A_T)

#矩阵不同维度上元素的均值计算
print("A所有元素的均值：",A.mean())
print("A按列均值：",A.mean(axis=0))
print("A按行均值：",A.mean(axis=1))

#矩阵不同维度上元素的排序
B = np.array([[6,2,4],
              [3,5,2],
              [5,7,3]])
print("B为\n",B)
print("B按列排序：\n",np.sort(B,axis=0))
print("B按行排序：\n",np.sort(B,axis=1))

#计算数据的标准差和方差
print("a的总体标准差：",np.std(a))
print("a的总体方差：",np.var(a))

print("a的样本标准差：",np.std(a,ddof=1))
print("a的样本方差：",np.var(a,ddof=1))

#产生正态分布随机数的二维数组
rand = np.random.default_rng(seed=42)
N = rand.normal(loc=0.0,scale=1.0,size=(4,3))
print("正态分布随机数的二维数组为\n",N)









