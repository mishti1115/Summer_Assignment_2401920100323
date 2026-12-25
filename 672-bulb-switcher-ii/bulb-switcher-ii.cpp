class Solution {
public:
    int flipLights(int n, int presses) {
        // Bulbs after the first six repeat the same toggle pattern.
        n = min(n, 6);

        set<string> states;

        for (int mask = 0; mask < 16; ++mask) {
            int buttonPresses = __builtin_popcount(static_cast<unsigned>(mask));

            // Any extra presses can be done in pairs, since pressing a
            // button twice restores the original state.
            if (buttonPresses <= presses &&
                (presses - buttonPresses) % 2 == 0) {

                string state(n, '1');

                for (int bulb = 1; bulb <= n; ++bulb) {
                    bool off = false;

                    if (mask & 1) off = !off;                         // all
                    if ((mask & 2) && bulb % 2 == 0) off = !off;     // even
                    if ((mask & 4) && bulb % 2 == 1) off = !off;     // odd
                    if ((mask & 8) && bulb % 3 == 1) off = !off;     // 3k + 1

                    if (off) state[bulb - 1] = '0';
                }

                states.insert(state);
            }
        }

        return states.size();
    }
};