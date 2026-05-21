/**
* @file HorseTraversal.cpp
 * @author shrrain-cs
 * @brief 最短路问题-单源BFS
 * @version 1.0
 * @date 2026-05-21
 *
 * 例题来源：洛谷 P1443 马的遍历
 * 题目链接：https://www.luogu.com.cn/problem/P1443
 *
 * 算法思路：
 * 1. 由于是求达到各个点的最短路，考虑使用BFS
 * 2. 分别设置数组记录答案和已经访问过的位置
 * 3. 队列存储待处理的点，队列里的每个点按FIFO的顺序向八个方向扩散
 * 4. 对于每个点，判断其是否越界或是否已访问，若符合要求就入队并记录答案和访问情况
 */

#include <bits/stdc++.h>    // 竞赛万能头文件
using namespace std;
#define int long long

int n,m,x,y;    // 棋盘的长宽，起点的位置
vector<vector<int>> dis;vector<vector<bool>> vis; // 记录到达棋盘不同位置的步数和访问过的位置
// 方向数组，记录马可以前进的八个方向
int dx[] = {2,1,2,1,-2,-1,-2,-1};
int dy[] = {1,2,-1,-2,1,2,-1,-2};
queue<pair<int,int>> qp; // 队列存储待处理的点，队列里的每个点按FIFO的顺序向八个方向扩散
// 广搜,方便找到最短步数
void bfs() {
    while (!qp.empty()) {
        int xx = qp.front().first, yy = qp.front().second;  // 提取队首坐标
        qp.pop();   // 队首已经扩散，将其出队
        // 将队首向八个方向扩散
        for (int i = 0 ; i  < 8 ; i++) {
            int nx = xx + dx[i], ny = yy + dy[i];
            if (nx <= 0 || nx > n || ny <= 0  || ny > m || vis[nx][ny]) continue;    // 防止搜索的点越界或已经访问
            vis[nx][ny] = true; // 符合要求，标记为已访问过
            qp.emplace(nx,ny);  // 将符合要求的点入队
            dis[nx][ny] = dis[xx][yy] + 1;    // 到搜索的点最短步数 = 到扩散源点的最短步数 + 1
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin >> n >> m >> x >> y;
    dis.resize(n+1,vector<int>(m+1,-1));
    vis.resize(n+1,vector<bool>(m+1,false));    // 设置数组大小，下标从1开始要多开1个
    dis[x][y] = 0;  // 将到达起点的最短步数设置为0
    vis[x][y] = true;   // 搜索时不可返回起点
    qp.emplace(x,y);    // 将起点入队，从起点进行扩散
    bfs();  // 进行广搜
    // 输出答案
    for (int i = 1 ; i <= n ; i++) {
        for (int j = 1 ; j <= m ; j++) {
            if (j != 1) cout <<" ";
            cout << dis[i][j];
        }
        cout << "\n";
    }
    return 0;
}
