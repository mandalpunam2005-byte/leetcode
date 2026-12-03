#include <vector>

using namespace std;

class Solution {
public:
    int countRangeSum(vector<int>& nums, int lower, int upper) {
        int n = static_cast<int>(nums.size());
        vector<long long> prefix(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefix[i + 1] = prefix[i] + nums[i];
        }
        vector<long long> temp(n + 1, 0);
        return sortAndCount(prefix, temp, 0, n + 1, lower, upper);
    }

private:
    int sortAndCount(vector<long long>& prefix, vector<long long>& temp,
                     int start, int end, long long lower, long long upper) {
        if (end - start <= 1) {
            return 0;
        }

        int mid = start + (end - start) / 2;
        int count = sortAndCount(prefix, temp, start, mid, lower, upper) +
                    sortAndCount(prefix, temp, mid, end, lower, upper);

        int lowPtr = mid;
        int highPtr = mid;
        for (int i = start; i < mid; ++i) {
            long long minTarget = prefix[i] + lower;
            long long maxTarget = prefix[i] + upper;

            while (lowPtr < end && prefix[lowPtr] < minTarget) {
                ++lowPtr;
            }
            while (highPtr < end && prefix[highPtr] <= maxTarget) {
                ++highPtr;
            }
            count += (highPtr - lowPtr);
        }

        int p1 = start;
        int p2 = mid;
        int idx = start;
        while (p1 < mid && p2 < end) {
            if (prefix[p1] <= prefix[p2]) {
                temp[idx++] = prefix[p1++];
            } else {
                temp[idx++] = prefix[p2++];
            }
        }
        while (p1 < mid) {
            temp[idx++] = prefix[p1++];
        }
        while (p2 < end) {
            temp[idx++] = prefix[p2++];
        }
        for (int k = start; k < end; ++k) {
            prefix[k] = temp[k];
        }

        return count;
    }
};