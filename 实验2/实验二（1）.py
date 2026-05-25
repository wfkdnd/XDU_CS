def statistics(text):
    ans = [0,0,0,0]     #从左到右依次是大写、小写、数字、其他的个数
    for char in text:
        if char.isupper():  #大写
            ans[0] += 1
        elif char.islower():    #小写
            ans[1] += 1
        elif char.isdigit():    #数字
            ans[2] += 1
        else:   #其他
            ans[3] += 1
    return tuple(ans)

if __name__ == '__main__':
    test = input("请输入一个字符串：")
    print(statistics(test))



