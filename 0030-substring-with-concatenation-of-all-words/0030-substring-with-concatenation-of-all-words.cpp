#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        vector<int> result;
        if (s.empty() || words.empty()) return result;

        int n = static_cast<int>(s.size());
        int wordLen = static_cast<int>(words[0].size());
        int numWords = static_cast<int>(words.size());
        int windowLen = wordLen * numWords;

        if (n < windowLen) return result;

        unordered_map<string, int> target;
        target.reserve(words.size());
        for (const string& w : words) {
            ++target[w];
        }

        for (int offset = 0; offset < wordLen; ++offset) {
            unordered_map<string, int> seen;
            int left = offset;
            int right = offset;
            int matched = 0;

            while (right + wordLen <= n) {
                string word = s.substr(right, wordLen);
                right += wordLen;

                auto it = target.find(word);
                if (it == target.end()) {
                    seen.clear();
                    matched = 0;
                    left = right;
                    continue;
                }

                ++seen[word];
                ++matched;

                while (seen[word] > it->second) {
                    string drop = s.substr(left, wordLen);
                    --seen[drop];
                    --matched;
                    left += wordLen;
                }

                if (matched == numWords) {
                    result.push_back(left);

                    string drop = s.substr(left, wordLen);
                    --seen[drop];
                    --matched;
                    left += wordLen;
                }
            }
        }

        return result;
    }
};