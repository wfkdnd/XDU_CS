def create_table():     #创建空的通讯录
    global table    #table为全局变量
    table = {}

def add_member(name,phone,email,workplace):     #添加
    if name in table:
        print("{n}已在通讯录中".format(n=name))
    else:
        table[name] = {'phone':phone,
                       'email':email,
                       'workplace':workplace}
        print("{n}成功加入通讯录".format(n=name))

def del_member(name):       #删除
    if name not in table:
        print("{n}不在通讯录中".format(n=name))
    else:
        del table[name]
        print("已将{n}删除".format(n=name))

def search_member(name):    #查询
    if name not in table:
        print("{n}不在通讯录中".format(n=name))
    else:
        print("姓名：{n}，电话：{p}，邮箱：{e}，工作单位：{w}"
              .format(n=name,
                      p=table[name]['phone'],
                      e=table[name]['email'],
                      w=table[name]['workplace']))

def output_all():       #输出全部
    if table:   #通讯录不为空
        print("以下是通讯录中所有人的信息：")
        for name in table:
            search_member(name)
    else:   #通讯录为空
        print("通讯录为空！")

if __name__ == '__main__':
    create_table()
    output_all()
    add_member('aaa','1234','5678@xx.com','A')
    add_member('bbb', '4321', '8765@xx.com', 'B')
    add_member('ccc', '4532', '8638@xx.com', 'C')
    add_member('aaa', '1234', '5678@xx.com', 'A')
    search_member('bbb')
    search_member('ddd')
    del_member('eee')
    del_member('aaa')
    output_all()

