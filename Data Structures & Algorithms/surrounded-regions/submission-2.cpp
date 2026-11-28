class Solution {
public:
    void solve(vector<vector<char>>& board) {
        if (board.empty() || board[0].empty()) {
            return;
        }

        const int rows = static_cast<int>(board.size());
        const int cols = static_cast<int>(board[0].size());
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (board[r][c] == 'O' && !visited[r][c]) {
                    vector<pair<int, int>> component;
                    bool touchesEdge = false;
                    collectComponent(board, visited, r, c, rows, cols, component, touchesEdge);

                    // Only capture if the ENTIRE connected 'O' component is away from the border
                    if (!touchesEdge) {
                        for (const auto& [cr, cc] : component) {
                            board[cr][cc] = 'X';
                        }
                    }
                }
            }
        }
    }

private:
    void collectComponent(const vector<vector<char>>& board,
                         vector<vector<bool>>& visited,
                         int r,
                         int c,
                         int rows,
                         int cols,
                         vector<pair<int, int>>& component,
                         bool& touchesEdge) {
        if (r < 0 || r >= rows || c < 0 || c >= cols) {
            return;
        }
        if (board[r][c] != 'O' || visited[r][c]) {
            return;
        }

        visited[r][c] = true;
        component.push_back({r, c});

        if (r == 0 || r == rows - 1 || c == 0 || c == cols - 1) {
            touchesEdge = true;
        }

        collectComponent(board, visited, r - 1, c, rows, cols, component, touchesEdge);
        collectComponent(board, visited, r + 1, c, rows, cols, component, touchesEdge);
        collectComponent(board, visited, r, c - 1, rows, cols, component, touchesEdge);
        collectComponent(board, visited, r, c + 1, rows, cols, component, touchesEdge);
    }
};