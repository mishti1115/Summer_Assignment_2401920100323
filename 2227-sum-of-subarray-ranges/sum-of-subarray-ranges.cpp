class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        return sumContributions(nums, true) - sumContributions(nums, false);
    }

private:
    long long sumContributions(const vector<int>& nums, bool asMaximum) {
        int n = nums.size();
        vector<int> st;
        long long total = 0;

        for (int i = 0; i <= n; ++i) {
            while (!st.empty() &&
                   (i == n || (asMaximum
                       ? nums[st.back()] < nums[i]
                       : nums[st.back()] > nums[i]))) {
                int mid = st.back();
                st.pop_back();

                int left = st.empty() ? -1 : st.back();
                long long leftChoices = mid - left;
                long long rightChoices = i - mid;

                total += 1LL * nums[mid] * leftChoices * rightChoices;
            }

            if (i < n) st.push_back(i);
        }

        return total;
    }
};