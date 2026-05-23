/**
* @file ScarletVanguard.cpp
 * @author shrrain-cs
 * @brief 最短路问题-多源BFS
 * @version 1.0
 * @date 2026-05-21
 *
 * 例题来源：洛谷 P1332 血色先锋队
 * 题目链接：https://www.luogu.com.cn/problem/P1332
 *
 * 算法思路：
 * 1. 由于是求达到各个点的最短路，考虑使用BFS
 * 2. 与单源BFS大体相同，但需用数组记录起点
 * 3. 由于有多个起点，我们假设有一个“超级源点”，到所有起点的距离都是0，我们从该点进行扩散，将每个起点入队后，记录到达每个起点的步数都是0，然后继续进行扩散
 * 4. 上面那种假设与题意是等价的，因此我们只需要将起点全部入队，然后进行单源问题的广搜即可
 */

#include <bits/stdc++.h>    // 竞赛万能头文件
using namespace std;
#define int long long

int n,m,a,b;
vector<vector<int>> dis;vector<vector<bool>> vis;vector<pair<int,int>> start,ans;   // 用数组记录起点和终点
// 方向数组，记录瘟疫扩散的四个方向
int dx[] = {0,1,0,-1};
int dy[] = {1,0,-1,0};
queue<pair<int,int>> qp; // 队列存储待处理的点，队列里的每个点按FIFO的顺序向四个方向扩散
// 广搜,方便找到最短步数
void bfs() {
    while (!qp.empty()) {
        int xx = qp.front().first, yy = qp.front().second;  // 提取队首坐标
        qp.pop();   // 队首已经扩散，将其出队
        // 将队首向四个方向扩散
        for (int i = 0 ; i  < 4 ; i++) {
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
    cin >> n >> m >> a >> b;
    start.resize(a);
    ans.resize(b);
    dis.resize(n+1,vector<int>(m+1,-1));
    vis.resize(n+1,vector<bool>(m+1,false));    // 设置数组大小，下标从1开始要多开1个
    for (int i = 0 ; i < a;i++) {
        cin >> start[i].first >> start[i].second;
        int x = start[i].first, y = start[i].second;
        dis[x][y] = 0;  // 将到达起点的最短步数设置为0
        vis[x][y] = true;   // 搜索时不可返回起点
        qp.emplace(x,y);    // 将所有起点入队，从起点进行扩散
    }
    for (int i = 0 ; i < b;i++) cin >> ans[i].first >> ans[i].second;
    bfs();  // 进行广搜
    // 输出到达每个终点的最短步
    for (int i = 0 ; i < b ; i++) {
        cout << dis[ans[i].first][ans[i].second] << "\n";
    }
    return 0;
}
