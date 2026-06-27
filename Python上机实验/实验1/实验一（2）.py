import math

#简单的加减乘除运算
a = int(input("请输入整数a："))
b = int(input("请输入整数b："))
add = a + b
print("相加的结果为{d}".format(d=add))
sub = a - b
print("相减的结果为{d}".format(d=sub))
mul = a * b
print("相乘的结果为{d}".format(d=mul))
div = a / b
print("相除的结果为{d}".format(d=div))
intDiv = a // b
print("整除的结果为{d}".format(d=intDiv))
mod = a % b
print("取余的结果为{d}".format(d=mod))

#调用math库的实验
divFloor = math.floor(div)
print("商向下取整的结果为{d}".format(d=divFloor))
divCeil = math.ceil(div)
print("商向上取整的结果为{d}".format(d=divCeil))
sqrt_a = math.sqrt(a)
sqrt_b = math.sqrt(b)
print("根号a为{c}，根号b为{d}".format(c=sqrt_a,d=sqrt_b))
square_a = math.pow(a, 2)
square_b = math.pow(b, 2)
print("a平方为{c}，b平方为{d}".format(c=square_a,d=square_b))
cube_a = math.pow(a, 3)
cube_b = math.pow(b, 3)
print("a立方为{c}，b立方为{d}".format(c=cube_a,d=cube_b))
ln_a = math.log(a)
ln_b = math.log(b)
print("a的自然对数为{c}，b的自然对数为{d}".format(c=ln_a,d=ln_b))
#math库还有很多内容，在此不再展示




