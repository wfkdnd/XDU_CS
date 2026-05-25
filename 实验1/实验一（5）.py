from random import randint

#没说随机数范围，这里默认为1-100的随机整数
numList = [randint(1,100) for i in range(20)]
numList[:10] = sorted(numList[:10])     #前10个正序
numList[10:] = sorted(numList[10:], reverse=True)   #后10个倒序
print(numList)