class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        int mx = 0;
        int minPrice = INT_MAX;

        for (auto &it : items) {
            mx = max(mx, it[0]);
            minPrice = min(minPrice, it[1]);
        }

        vector<int> freq(mx + 1, 0);

        for (auto &it : items) {
            freq[it[0]]++;
        }

        // Count items having factors divisible by i
        for (int i = 1; i <= mx; i++) {
            for (int j = 2 * i; j <= mx; j += i) {
                freq[i] += freq[j];
            }
        }

        // Sort according to price
        sort(items.begin(), items.end(),
             [](const vector<int>& a, const vector<int>& b) {
                 return a[1] < b[1];
             });

        long long ans = 0;
        long long rem = budget;

        for (auto &it : items) {
            int factor = it[0];
            int price = it[1];

            if (price > 2LL * minPrice)
                break;

            int gain = freq[factor] - 1;

            if (gain <= 0)
                continue;

            long long take = min((long long)gain, rem / price);

            ans += take * 2;
            rem -= take * price;
        }

        // Spend remaining budget on cheapest item
        ans += rem / minPrice;

        return (int)ans;
    }
};