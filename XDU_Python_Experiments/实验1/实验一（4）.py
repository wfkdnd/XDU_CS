from random import randint

dic = {}
numList = [randint(0,100) for i in range(1000)]     #1000个随机数
for i in numList:
    dic[i] = dic.get(i,0) + 1
for i in sorted(dic):   #对字典的键进行正序排序
    print("元素为{num},出现次数为{cnt}".format(num=i,cnt=dic[i]))