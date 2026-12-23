class Solution {
public:
    void generate(vector<int>& nums, int start, int end, vector<long long>& sums) {
        int n = end - start;
        for (int mask = 0; mask < (1 << n); mask++) {
            long long sum = 0;

            for (int i = 0; i < n; i++) {
                if (mask & (1 << i)) {
                    sum += nums[start + i];
                }
            }
            sums.push_back(sum);
        }
    }
    int minAbsDifference(vector<int>& nums, int goal) {
        int n = nums.size();
        vector<long long> left, right;
        generate(nums, 0, n / 2, left);
        generate(nums, n / 2, n, right);
        sort(right.begin(), right.end());
        long long ans = LLONG_MAX;
        for (long long x : left) {
            long long target = goal - x;
            auto it = lower_bound(right.begin(), right.end(), target);
            if (it != right.end()) {
                ans = min(ans, abs(x + *it - goal));
            }
            if (it != right.begin()) {
                --it;
                ans = min(ans, abs(x + *it - goal));
            }
        }
        return (int)ans;
    }
};