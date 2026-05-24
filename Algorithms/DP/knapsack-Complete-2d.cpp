/**
* @file knapsack-Complete-2d.cpp
 * @author shrrain-cs
 * @brief  背包DP-完全背包（二维）
 * @version 1.0
 * @date 2026-05-24
 *
 * 例题来源：AcWing 3. 完全背包问题
 * 题目链接：https://www.acwing.com/problem/content/3/
 *
 * 算法思路：
 * 1. 问题与01背包的区别仅在于，不同物品可以重复选
 * 2. 分析每个状态，可知，如果背包容量小于w[i]，说明一定不能选第i个物品，此时dp[i][j]就等于上一轮状态dp[i-1][j]，与01背包相同
 * 4. 如果背包容量大于等于w[i]，说明可以选择第i个物品，此时就要考虑选和不选两种情况，不选即上一轮状态dp[i-1][j],与01背包相同
 * 5. 若选，说明我们要进行两轮选择，首先是第i个物品，他消耗了w[i]的容量，增加了v[i]的价值这也与01背包相同，但与01背包不同的是，第二轮可以再次选择物品i，也就是是背包容量是j-w[i]时，在前i个物品里面选择的最大价值，所以该选择的最大价值应该是dp[i][j-w[i]] + v[i]
 * 6. 由于是求dp[i][j]的最大价值，所以取两种决策的最大值（最大值是一个方案，只能选一种）即可，与01背包相同
 * 7. 分析状态转移方程，我们知道要求dp[i][j]，要知道dp[i][m]的状态(m < j)和dp[i-1][j]的状态，所以我们将dp数组初始化为0，也将i和j按顺序遍历即可，与01背包相同
 */
#include <bits/stdc++.h>    // 竞赛万能头文件
using namespace std;
#define int long long

int n,v;
vector<int> weight,value;   // 物品的质量与价值
vector<vector<int>> dp; // 状态数组，表示背包容量为j，在前i个物品选时的最大价值

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin >> n >> v;
    weight.resize(n+1);
    value.resize(n+1);
    dp.resize(n+1,vector<int>(v+1,0));  // 初始化为0，方便状态转移
    for (int i = 1 ; i <= n ; i ++) {
        cin >> weight[i] >> value[i];
    }
    // 进行状态转移
    for (int i = 1 ; i <= n ; i++) {
        for (int j = 1 ;j <= v ; j++) {
            dp[i][j] = dp[i-1][j];  // 现将状态全部更新为上一轮，若能装下第i个物品再作比较
            if(j >= weight[i])dp[i][j] = max(dp[i][j],dp[i][j-weight[i]]+value[i]);
        }
    }
    cout << dp[n][v];   // 输出最终答案
    return 0;
}
