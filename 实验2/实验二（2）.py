def findmax_and_sum(*args):
    if not args:
        print("未输入任何参数！")
        return
    print("最大值为{m}".format(m=max(args)))
    print("所有整数之和为{s}".format(s=sum(args)))

if __name__ == "__main__":
    numList = list(map(int,input("请输入：").split()))
    findmax_and_sum(*numList)
