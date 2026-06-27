#用GB2312编码格式将“中国China”写入test.txt文件
with open('test.txt','w',encoding = 'GB2312') as f:
    f.write('中国China')

file_name = input("请输入文件名：")
code_mode = input("请输入该文件的编码格式：")

#读文件
with open(file_name, "r",encoding=code_mode) as f:
    content = f.read()

#用utf-8写文件
new_file_name = '_'.join(['utf8',file_name])
with open(new_file_name,'w',encoding='utf-8') as f:
    f.write(content)


