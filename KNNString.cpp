#include "KNNString.h"
#include <vector>
#include <algorithm>

KNNString::KNNString() : KNN<NetworkDevice*>(1) {}
KNNString::KNNString(int k) : KNN<NetworkDevice*>(k) {}

int KNNString::levenshteinDistance(const std::string& s1, const std::string& s2)
{
    const int n = (int)s1.size();
    const int m = (int)s2.size();

   
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));

    for (int i = 0; i <= n; ++i) dp[i][0] = i;
    for (int j = 0; j <= m; ++j) dp[0][j] = j;

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;

            dp[i][j] = std::min({
                dp[i - 1][j] + 1,      
                dp[i][j - 1] + 1,      
                dp[i - 1][j - 1] + cost 
            });
        }
    }
    return dp[n][m];
}

double KNNString::similarityMeasure(NetworkDevice*& a, NetworkDevice*& b)
{
    
    std::string sa = a->getVendor() + "|" + a->getLocation() + "|" + a->getOsVersion();
    std::string sb = b->getVendor() + "|" + b->getLocation() + "|" + b->getOsVersion();

   
    return (double)levenshteinDistance(sa, sb);
}
