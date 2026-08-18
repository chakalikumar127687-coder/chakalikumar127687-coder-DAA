#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
    int n, amount;

    cout << "Enter number of coins: ";
    cin >> n;

    vector<int> coins(n);

    cout << "Enter coin denominations: ";
    for (int i = 0; i < n; i++)
    {
        cin >> coins[i];
    }

    cout << "Enter amount: ";
    cin >> amount;

    // dp[i][j] = minimum coins needed to make amount j
    // using first i coins
    vector<vector<int>> dp(n + 1, vector<int>(amount + 1));

    // For amount 0, zero coins are required
    for (int i = 0; i <= n; i++)
    {
        dp[i][0] = 0;
    }

    // If no coins are available, amount cannot be formed
    for (int j = 1; j <= amount; j++)
    {
        dp[0][j] = amount + 1;
    }

    // Fill the DP table
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= amount; j++)
        {
            if (coins[i - 1] <= j)
            {
                // Either don't use the coin
                // or use the coin
                dp[i][j] = min(dp[i - 1][j],
                               dp[i][j - coins[i - 1]] + 1);
            }
            else
            {
                // Coin is larger than current amount
                dp[i][j] = dp[i - 1][j];
            }
        }
    }

    if (dp[n][amount] > amount)
    {
        cout << "Amount cannot be formed." << endl;
    }
    else
    {
        cout << "Minimum number of coins required = "
             << dp[n][amount] << endl;
    }

    return 0;
}