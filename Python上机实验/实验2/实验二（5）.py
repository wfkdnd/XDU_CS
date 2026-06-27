def isPrime(n):
    if n < 2:
        return False
    for i in range(2,int(n**0.5)+1):
        if n % i == 0:
            return False
    return True

def primeGenerator(start,end):      #生成器函数
    for num in range(start,end+1):
        if isPrime(num):
            yield num

if __name__ == '__main__':
    start = int(input("请输入起始位置："))
    end = int(input("请输入终止位置："))
    g = primeGenerator(start,end)   #创建生成器对象
    total = sum(g)      #求和
    print("{s}到{e}范围内的质数求和的结果为{t}".format(s=start,e=end,t=total))
