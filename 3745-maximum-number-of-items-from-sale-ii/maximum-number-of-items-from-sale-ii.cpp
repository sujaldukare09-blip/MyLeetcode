class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        int maxFactor = 0;
        int minPrice = INT_MAX;

        // Find maximum factor and minimum price
        for (auto& item : items) {
            maxFactor = max(maxFactor, item[0]);
            minPrice = min(minPrice, item[1]);
        }

        // Count frequency of each factor
        vector<int> freq(maxFactor + 1, 0);

        for (auto& item : items) {
            freq[item[0]]++;
        }

        // Count items whose factors are multiples of each factor
        for (int i = 1; i <= maxFactor; i++) {
            for (int j = 2 * i; j <= maxFactor; j += i) {
                freq[i] += freq[j];
            }
        }

        // Sort items by price
        sort(items.begin(), items.end(),
             [](const vector<int>& a, const vector<int>& b) {
                 return a[1] < b[1];
             });

        long long ans = 0;
        long long remaining = budget;

        // Greedily buy items that provide free copies
        for (auto& item : items) {
            int factor = item[0];
            int price = item[1];

            // Buying two cheapest items is better
            if (price > 2LL * minPrice) {
                break;
            }

            int freeCount = freq[factor] - 1;

            if (freeCount <= 0) {
                continue;
            }

            long long canBuy = remaining / price;

            long long buy = min((long long)freeCount, canBuy);

            ans += buy * 2;
            remaining -= buy * price;
        }

        // Spend remaining budget on the cheapest item
        ans += remaining / minPrice;

        return (int)ans;
    }
};