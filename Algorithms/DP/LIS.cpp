/**
* @file LIS.cpp
 * @author shrrain-cs
 * @brief  线性DP-最长上升子序列问题
 * @version 1.0
 * @date 2026-05-25
 *
 * 例题来源：洛谷 3637 最长上升子序列
 * 题目链接：https://www.luogu.com.cn/problem/B3637
 *
 * 算法思路：
 * 1. 分析这个问题，我们把 i 从1到n遍历，当前的阶段是第i个数，设状态dp[i]表示以第 i 个数结尾的最长上升子序列长度，最终答案是所有dp[i]的最大值
 * 2. 考虑状态转移问题，如果需要第i个数为末尾，那他就要拼到前面的序列上，前提是第i个数比拼的序列的末尾数大，因此我们遍历1到i(设为j)，dp[i]为符合要求的j(即第j个数小于第i个数)的dp[j]的最大值再加一（也就是序列加上它本身）
 * 3. 我们需要考虑初始条件，显然，如果不考虑状态转移，最长子序列就是他本身，也就是说长度为1，因此把dp初始化为1
 * 4. 状态转移完成后，dp数组的最大值即为答案
 */
#include <bits/stdc++.h>    // 竞赛万能头文件
using namespace std;
#define int long long

vector<int> dp; // 表示设置第i个数为序列末尾时的最长上升子序列

signed main() {
    int n;
    cin >> n;
    vector<int> v(n+1);
    for (int i = 1 ; i <= n; i++) cin >> v[i];  // 输入题目的序列
    dp.resize(n+1,1);   // 设置dp数组的大小为n+1，下标1-n
    //  进行状态转移
    for (int i = 1 ; i <= n ; i ++) {
        for (int j = 1 ; j < i ; j++) {
             if (v[i] > v[j]) dp[i] = max(dp[j]+1,dp[i]);
        }
    }
    int ans = -1;
    for (int i = 1; i <= n ; i++) ans = max(ans,dp[i]); // 答案取dp数组的最大值
    cout << ans;    // 输出答案
    return 0;
}
