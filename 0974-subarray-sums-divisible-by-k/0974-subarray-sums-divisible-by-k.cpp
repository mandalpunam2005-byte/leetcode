class Solution {
public:
    int subarraysDivByK(vector<int>& nums, int k) {
        vector<int> remCount(k, 0);
        remCount[0] = 1;

        long long prefixSum = 0;
        int answer = 0;

        for (int num : nums) {
            prefixSum += num;
            int rem = static_cast<int>(((prefixSum % k) + k) % k);
            answer += remCount[rem];
            remCount[rem]++;
        }

        return answer;
    }
};
