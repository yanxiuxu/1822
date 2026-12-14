#include <bits/stdc++.h>

using ld = long double;
using uint = unsigned int;
using ull = unsigned long long;

int sort(int l,int r,int t,const std::vector<std::pair<int,int>> &map){
    if(l >= r) return -1;
    if(t < map[l].second || t > map[r - 1].second) return -1;
    if(l + 1 == r) return (map[l].second == t)? map[l].first : -1;
    int m = (r - l) / 2 + l;
    if(map[m].second > t) return sort(l,m,t,map);
    return (sort(m,r,t,map));
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int Q = 0;
    std::cin >> Q;
    for(int I = 0;I < Q;I ++){
        int T = 0;
        int p,q,a,g,x = 0,y,r,c1,c2;
        std::cin >> q >> g >> y >> T;
        p = 2 * q + 1;
        int m = std::sqrt(p);
        std::vector<std::pair<int,int>> map;
        int g_1 = 1, b = g % p;
        for(int e = p - 2; e; e >>= 1, b = 1ll * b * b % p) if(e & 1) g_1 = 1ll * g_1 * b % p;
        int g_j = 1;
        for(int j = 0;j < m; j++){
            map.emplace_back( j, (g_j) % p);
            g_j = 1ll * g_j * g_1 % p;
        }
        int g_m = 1;
        for(int i = 0;i < m;i ++){
            g_m = 1ll * g_m * g % p;
        }
        std::sort(map.begin(), map.end(), [](const auto& a, const auto& b) { return a.second < b.second; });
        int g_im = y % p;
        int j;
        for(int i = 0;i < m;i ++){
            int l = 0,r = m;
            j = sort(l,r,g_im,map);
            if(j != -1){
                x = (int)((q - (1ll * i * m + j) % q) % q);
                break;
            }
            g_im = 1ll * g_im * g_m % p;
        }
        for(int J = 0;J < T; J ++){
            std::cin >> c1 >>c2;
            int temp = (q - x) % q;
            int pow = c1;
            int r = 1;
            for(int i = 1;temp > 0;i ++){
                int e = temp % 2;
                if(e) r = 1ll * r * pow % p;
                pow = 1ll * pow * pow % p;
                temp = temp / 2;
            }
            m = (int)(1ll * r * (c2 % p) % p);
            std::cout << m << (J + 1 == T ? "\n" : " ");
        }
    }
    return 0;
}
