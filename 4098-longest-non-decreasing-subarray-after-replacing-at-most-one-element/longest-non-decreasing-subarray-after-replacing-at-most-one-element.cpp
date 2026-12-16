class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        vector<int> left(n, 1), right(n, 1);

        // left[i]: longest non-decreasing subarray ending at i
        for (int i = 1; i < n; ++i) {
            if (nums[i - 1] <= nums[i])
                left[i] = left[i - 1] + 1;
        }

        // right[i]: longest non-decreasing subarray starting at i
        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1])
                right[i] = right[i + 1] + 1;
        }

        int answer = 1;

        for (int i = 0; i < n; ++i) {
            // Replace nums[i], extending from the left or right.
            answer = max(answer, left[i] + 1);
            answer = max(answer, right[i] + 1);

            // Bridge both sides with one replacement if possible:
            // choose a value between nums[i - 1] and nums[i + 1].
            if (i > 0 && i + 1 < n && nums[i - 1] <= nums[i + 1]) {
                answer = max(answer, left[i - 1] + 1 + right[i + 1]);
            }
        }

        return min(answer, n);
    }
};