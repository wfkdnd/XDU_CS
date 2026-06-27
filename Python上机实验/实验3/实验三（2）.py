import math

#定义形状基类-------------------------------------------
class Shape:
    #初始化面积和周长
    def __init__(self):
        self.area_val = 0
        self.perimeter_val = 0

    #计算面积
    def area(self):
        print("请调用子类area()进行面积计算")

    #计算周长
    def perimeter(self):
        print("请调用子类perimeter()进行周长计算")

#三角形子类--------------------------------------------
class Triangle(Shape):
    def __init__(self,a,b,c):
        a, b, c = float(a), float(b), float(c)
        if a <= 0 or b <= 0 or c <= 0:
            raise ValueError("长度不能为非正数")
        if a + b <= c or a + c <= b or b + c <= a:
            raise ValueError("三边长度要求无法组成三角形")
        super().__init__()
        self.a = a
        self.b = b
        self.c = c

    #重载基类两个方法
    def area(self):
        #海伦公式
        p = (self.a + self.b + self.c) / 2
        self.area_val = math.sqrt(
            p * (p - self.a) * (p - self.b) * (p - self.c)
        )

    def perimeter(self):
        self.perimeter_val = self.a + self.b + self.c

#矩形子类---------------------------------------------
class Rectangle(Shape):
    def __init__(self,length,width):
        length, width = float(length), float(width)
        if length <= 0 or width <= 0:
            raise ValueError("长度不能为非正数")
        super().__init__()
        self.length = length
        self.width = width

    #重载基类两个方法
    def area(self):
        self.area_val = self.length * self.width

    def perimeter(self):
        self.perimeter_val = (self.length + self.width) * 2

#圆子类-----------------------------------------------
class Circle(Shape):
    def __init__(self,radius):
        radius = float(radius)
        if radius <= 0:
            raise ValueError("长度不能为非正数")
        super().__init__()
        self.radius = radius

    #重载基类两个方法
    def area(self):
        self.area_val = math.pi * self.radius * self.radius

    def perimeter(self):
        self.perimeter_val = 2 * math.pi * self.radius


if __name__ == '__main__':
    #三角形对象测试
    a, b, c = map(float, input("输入三角形的三边长：").split())
    tri = Triangle(a,b,c)
    tri.area()
    tri.perimeter()
    print("三角形的面积是{a}，周长是{p}"
          .format(a=tri.area_val,p=tri.perimeter_val))

    #矩形对象测试
    length, width = map(float, input("输入矩形的长和宽：").split())
    rect = Rectangle(length,width)
    rect.area()
    rect.perimeter()
    print("矩形的面积是{a}，周长是{p}"
          .format(a=rect.area_val, p=rect.perimeter_val))

    #圆对象测试
    r = float(input("输入圆的半径："))
    cir = Circle(r)
    cir.area()
    cir.perimeter()
    print("圆的面积是{a}，周长是{p}"
          .format(a=cir.area_val, p=cir.perimeter_val))








