class Solution {
    isBipartite(adj) {
        let n = adj.length;
        let color = new Array(n).fill(-1);

        for (let i = 0; i < n; i++) {
            if (color[i] === -1) {
                let queue = [i];
                let front = 0;

                color[i] = 0;

                while (front < queue.length) {
                    let node = queue[front++];

                    for (let neighbor of adj[node]) {
                        if (color[neighbor] === -1) {
                            color[neighbor] = 1 - color[node];
                            queue.push(neighbor);
                        }
                        else if (color[neighbor] === color[node]) {
                            return false;
                        }
                    }
                }
            }
        }

        return true;
    }
}
