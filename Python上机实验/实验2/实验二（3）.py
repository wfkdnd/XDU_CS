'''
从https://docs.python.org/3/library/functions.html#sorted查询到以下内容：
sorted(iterable, /, *, key=None, reverse=False)
Return a new sorted list from the items in iterable.
'''

def mySorted(iterable,key=None,reverse=False):
    List = list(iterable)
    n = len(List)
    #冒泡排序
    for i in range(n):
        for j in range(n-i-1):
            if key is None:
                val_a = List[j]
                val_b = List[j+1]
            else:
                val_a = key(List[j])
                val_b = key(List[j+1])
            if reverse:     #降序
                if val_a < val_b:
                    List[j], List[j+1] = List[j+1], List[j]
            else:   #升序
                if val_a > val_b:
                    List[j], List[j+1] = List[j+1], List[j]
    return List

if __name__ == '__main__':
    from random import randint
    numL = [randint(1,100) for i in range(10)]
    print("升序:{l}".format(l=mySorted(numL)))    #测试升序
    print("降序:{l}".format(l=mySorted(numL,reverse=True)))   #测试降序
    #使用lambda函数
    print("以个位大小排序：{l}".format(l=mySorted(numL,key=lambda x: x%10)))
    #测试key参数
    strL = ['a','Xidian','university','computer','S','science']
    print("正常排序:{l}".format(l=mySorted(strL)))
    print("按小写字母排序:{l}".format(l=mySorted(strL,key=str.lower)))
    print("按字符串长度排序:{l}".format(l=mySorted(strL,key=len)))

