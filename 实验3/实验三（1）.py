#定义栈类
class Stack:
    #初始化栈
    def __init__(self):
        self.stack = []

    #入栈
    def push(self,value):
        self.stack.append(value)

    #出栈
    def pop(self):
        if self.stack:
            return self.stack.pop()
        else:
            raise IndexError("Stack is empty")

    #取栈顶
    def top(self):
        if self.stack:
            return self.stack[-1]
        else:
            raise IndexError("Stack is empty")

    #判断是否栈空
    def is_empty(self):
        return not self.stack

    #栈大小
    def size(self):
        return len(self.stack)

if __name__ == "__main__":
    #创建栈对象
    st = Stack()
    #对栈对象进行测试
    if st.is_empty():
        print("现在栈为空")
    st.push('x')
    print("x入栈")
    st.push('d')
    print("d入栈")
    st.push('u')
    print("u入栈")
    print("现在栈的大小为{s}".format(s=st.size()))
    print("现在栈顶元素为{t}".format(t=st.top()))
    print("出栈操作也可以取栈顶：{p}".format(p=st.pop()))
    print("一个元素出栈后的栈顶为{t}".format(t=st.top()))
    if not st.is_empty():
        print("现在栈非空")










