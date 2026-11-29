#include <vector>
#include <string>
#include <unordered_map>

class Solution {
public:
    std::vector<int> findAnagrams(std::string s, std::string p) {
        std::vector<int> result;
        int s_len = s.length();
        int p_len = p.length();
        
        if (s_len < p_len) return result;
        
        std::vector<int> p_count(26, 0);
        std::vector<int> s_count(26, 0);
        
        // Count frequencies for string p and the first window in s
        for (int i = 0; i < p_len; i++) {
            p_count[p[i] - 'a']++;
            s_count[s[i] - 'a']++;
        }
        
        if (p_count == s_count) {
            result.push_back(0);
        }
        
        // Slide the window across string s
        for (int i = p_len; i < s_len; i++) {
            // Add the new character to the right of the window
            s_count[s[i] - 'a']++;
            // Remove the old character from the left of the window
            s_count[s[i - p_len] - 'a']--;
            
            // Compare frequency vectors
            if (p_count == s_count) {
                result.push_back(i - p_len + 1);
            }
        }
        
        return result;
    }
};