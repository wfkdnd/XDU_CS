import numpy as np
import matplotlib.pyplot as plt

plt.rcParams['font.sans-serif'] = ['SimHei']    #显示中文
plt.rcParams['axes.unicode_minus'] = False   #正常显示负号

#绘制正余弦曲线
x = np.linspace(-2 * np.pi, 2 * np.pi, 100)
y_sin = np.sin(x)
y_cos = np.cos(x)

plt.figure()
plt.plot(x,y_sin,label='sin(x)')
plt.plot(x,y_cos,label='cos(x)')
plt.title("正余弦曲线")
plt.xlabel("x")
plt.ylabel("y")
plt.grid(True)      #显示网格
plt.legend()    #显示图例
plt.show()

#绘制散点图
rand = np.random.default_rng(seed=42)
d = rand.normal(loc=0.0,scale=5.0,size=50)
xs = np.linspace(0,100,50)
ys = 2 * xs + 10 + d     #给一次函数加上正态分布的随机噪声

plt.figure()
plt.scatter(xs,ys,s=20)
plt.title("散点图")
plt.xlabel("x")
plt.ylabel("y")
plt.grid(True)
plt.show()

#绘制饼状图
labels = ['A',"B","C","D","E"]
percents = [35,20,25,5,15]
explode = [0.05,0,0,0,0]    #将A分离出来突出显示

plt.figure()
plt.pie(percents,labels=labels,autopct="%.1f%%",explode=explode)
plt.title("饼状图")
plt.show()

#绘制柱状图
subjects = ['A','B','C','D','E']
scores = [95,64,92,79,86]

plt.figure()
bars = plt.bar(subjects,scores)
plt.title("柱状图")
plt.xlabel("课程")
plt.ylabel("分数")
plt.bar_label(bars,fmt="%d",padding=2)
plt.show()

#绘制多个图形在一起显示
fig, ax = plt.subplots(2,2,figsize=(12,12))

ax[0,0].plot(x,y_sin,label='sin(x)')
ax[0,0].plot(x,y_cos,label='cos(x)')
ax[0,0].set_title("正余弦曲线")
ax[0,0].set_xlabel("x")
ax[0,0].set_ylabel("y")
ax[0,0].grid(True)
ax[0,0].legend()

ax[0,1].scatter(xs,ys,s=5)
ax[0,1].set_title("散点图")
ax[0,1].set_xlabel("x")
ax[0,1].set_ylabel("y")
ax[0,1].grid(True)

ax[1,0].pie(percents,labels=labels,autopct="%.1f%%",explode=explode)
ax[1,0].set_title("饼状图")

ax_bars = ax[1,1].bar(subjects,scores)
ax[1,1].set_title("柱状图")
ax[1,1].set_xlabel("课程")
ax[1,1].set_ylabel("分数")
ax[1,1].bar_label(ax_bars,fmt="%d",padding=2)

fig.suptitle("四幅图同时展示")
fig.show()

#绘制三维图形
cube_x = np.linspace(-10,10,50)
cube_y = np.linspace(-10,10,50)
cube_x, cube_y = np.meshgrid(cube_x,cube_y)
z = cube_x ** 2 - cube_y ** 2   #马鞍面

fig_cube = plt.figure()
ax = fig_cube.add_subplot(111, projection='3d')
ax.plot_surface(cube_x,cube_y,z)
ax.set_title("马鞍面")
ax.set_xlabel("x")
ax.set_ylabel("y")
ax.set_zlabel("z")
plt.show()








