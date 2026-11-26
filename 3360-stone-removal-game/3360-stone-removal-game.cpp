class Solution {
public:
    bool canAliceWin(int n) {
        int removeCount = 10;
        int turns = 0;

        while (n >= removeCount) {
            n -= removeCount;
            removeCount--;
            turns++;
        }

        return turns % 2 == 1;
    }
};