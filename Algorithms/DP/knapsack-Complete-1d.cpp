/**
* @file knapsack-Complete-1d.cpp
 * @author shrrain-cs
 * @brief  背包DP-完全背包（一维）
 * @version 1.0
 * @date 2026-05-25
 *
 * 例题来源：AcWing 3. 完全背包问题
 * 题目链接：https://www.acwing.com/problem/content/3/
 *
 * 算法思路：
 * 1. 本文件为完全背包的滚动数组解法，问题分析同二维数组做法，仅状态和状态转移方程及遍历方式有变
 * 2. 状态dp[j]仍然表示背包容量为j，在前i个物品选时的最大价值，但不存储前几轮的状态，这与01背包相同
 * 3. 为了满足dp数组进行状态转移时，由于可以重复选取，调用状态数组仍是本轮（即i个物品时）的状态，考虑到状态转移方程中每个状态与上一轮继承下来的状态(即滚动数组该位置本身)和本轮前侧的状态相关，我们选择从左往右遍历j，使得每次更新状态时调用的dp[j-weight[i]]仍然是本轮的状态
 * 4. 由于只有j小于w[i]时只需要继承上一轮的状态，即滚动数组不变，我们的j可以直接从w[i]开始遍历
 * 5. 状态转移完成后dp[V]即为最终答案
 */
#include <bits/stdc++.h>    // 竞赛万能头文件
using namespace std;
#define int long long

int n,v;
vector<int> weight,value;   // 物品的质量与价值
vector<int> dp; // 状态数组，表示背包容量为j，在前i个物品选时的最大价值

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin >> n >> v;
    weight.resize(n+1);
    value.resize(n+1);
    dp.resize(v+1,0);  // 初始化为0，方便状态转移
    for (int i = 1 ; i <= n ; i ++) {
        cin >> weight[i] >> value[i];
    }
    // 进行状态转移
    for (int i = 1 ; i <= n ; i++) {
        for (int j = weight[i] ; j <= v ; j++) {
            dp[j] = max(dp[j],dp[j-weight[i]]+value[i]);
        }
    }
    cout << dp[v];   // 输出最终答案
    return 0;
}
