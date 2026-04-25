#include <bits/stdc++.h>
using namespace std;

struct Treap {
    struct Node {
        long long key;
        uint32_t pr;
        int sz;
        Node *l, *r;
        Node(long long k, uint32_t p): key(k), pr(p), sz(1), l(nullptr), r(nullptr) {}
    };
    Node* root;
    std::mt19937 rng;
    Treap(): root(nullptr), rng(712367u) {}
    Treap(const Treap& other): root(nullptr), rng(712367u) { root = clone(other.root); }
    Treap& operator=(const Treap& other){ if(this!=&other){ clear(root); root = clone(other.root);} return *this; }
    ~Treap(){ clear(root); }

    static int sz(Node* t){ return t ? t->sz : 0; }
    static void pull(Node* t){ if(t) t->sz = 1 + sz(t->l) + sz(t->r); }

    static Node* clone(Node* t){ if(!t) return nullptr; Node* n = new Node(t->key, t->pr); n->l = clone(t->l); n->r = clone(t->r); pull(n); return n; }
    static void clear(Node* t){ if(!t) return; clear(t->l); clear(t->r); delete t; }

    void split(Node* t, long long key, Node*& a, Node*& b){
        if(!t){ a=b=nullptr; return; }
        if(key < t->key){ split(t->l, key, a, t->l); b = t; pull(t); }
        else { split(t->r, key, t->r, b); a = t; pull(t); }
    }
    Node* merge(Node* a, Node* b){
        if(!a||!b) return a? a:b;
        if(a->pr > b->pr){ a->r = merge(a->r, b); pull(a); return a; }
        else { b->l = merge(a, b->l); pull(b); return b; }
    }

    bool contains(long long key) const { Node* t=root; while(t){ if(key==t->key) return true; t = key < t->key ? t->l : t->r; } return false; }

    bool insert(long long key){ if(contains(key)) return false; uint32_t pr = rng(); Node* n = new Node(key, pr); Node *a,*b; split(root, key, a, b); root = merge(merge(a,n), b); return true; }

    bool erase(long long key){ // returns true if erased
        Node *a,*b,*c; split(root, key-1, a, b); split(b, key, b, c); bool ok = (b!=nullptr); if(b){ clear(b); b=nullptr; } root = merge(a,c); return ok; }

    // number of keys < x
    int rank_less(long long x) const { Node* t=root; int cnt=0; while(t){ if(x<=t->key){ t=t->l; } else { cnt += 1 + sz(t->l); t=t->r; } } return cnt; }

    int count_range(long long l, long long r) const {
        if(l>r) return 0; int less_l = rank_less(l); int le_r = rank_less(r) + (contains(r)?1:0); return le_r - less_l; }

    // predecessor: max key < x; returns pair(found, value)
    pair<bool,long long> predecessor(long long x) const {
        Node* t=root; bool found=false; long long ans=0; while(t){ if(x<=t->key){ t=t->l; } else { found=true; ans=t->key; t=t->r; } } return {found, ans}; }
    // successor: min key > x
    pair<bool,long long> successor(long long x) const {
        Node* t=root; bool found=false; long long ans=0; while(t){ if(x>=t->key){ t=t->r; } else { found=true; ans=t->key; t=t->l; } } return {found, ans}; }
};

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    vector<Treap> S(1); // S[0] exists
    long long cur_val = 0; int cur_set = -1; bool valid=false;
    int op; while ( (cin>>op) ){ if(op==0){ long long a,b; cin>>a>>b; if((size_t)a>=S.size()) S.resize(a+1); bool ins = S[a].insert(b); if(ins){ cur_set=a; cur_val=b; valid=true; } } else if(op==1){ long long a,b; cin>>a>>b; if(valid && cur_set==(int)a && cur_val==b) valid=false; if((size_t)a>=S.size()) S.resize(a+1); S[a].erase(b); } else if(op==2){ long long a; cin>>a; if((size_t)a>=S.size()) S.resize(a+1); S.push_back(S[a]); } else if(op==3){ long long a,b; cin>>a>>b; if((size_t)a>=S.size()) S.resize(a+1); bool has = S[a].contains(b); if(has){ cout<<"true\n"; cur_set=a; cur_val=b; valid=true; } else { cout<<"false\n"; } } else if(op==4){ long long a,b,c; cin>>a>>b>>c; if((size_t)a>=S.size()) S.resize(a+1); long long l=min(b,c), r=max(b,c); int cnt = S[a].count_range(l,r); cout<<cnt<<"\n"; } else if(op==5){ if(valid){ auto pr = S[cur_set].predecessor(cur_val); if(pr.first){ cur_val = pr.second; cout<<cur_val<<"\n"; } else { valid=false; cout<<"-1\n"; } } else { cout<<"-1\n"; } } else if(op==6){ if(valid){ auto su = S[cur_set].successor(cur_val); if(su.first){ cur_val = su.second; cout<<cur_val<<"\n"; } else { valid=false; cout<<"-1\n"; } } else { cout<<"-1\n"; } } }
    return 0;
}
