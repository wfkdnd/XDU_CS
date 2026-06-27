year = int(input("请输入4位年份："))
if year % 400 == 0 or year % 4 == 0 and year % 100 != 0:
    print("{y}年是闰年".format(y=year))
else:
    print("{y}年不是闰年".format(y=year))