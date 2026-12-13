#include "DS.h"

static int node_height(const Elm *n)
{
        return n ? n->height : 0;
}

static int node_len(const Elm *n)
{
        return n ? n->len : 0;
}

static void update_node(Elm *n)
{
        if (!n) return;
        int lh = node_height(n->L);
        int rh = node_height(n->R);
        n->height = 1 + (lh > rh ? lh : rh);
        n->len = 1 + node_len(n->L) + node_len(n->R);
}

static Elm *create_node(int x)
{
        Elm *n = (Elm *)malloc(sizeof(Elm));
        if (!n) return NULL;
        n->x = x;
        n->height = 1;
        n->len = 1;
        n->L = NULL;
        n->R = NULL;
        return n;
}

static Elm *insert_node(Elm *n, int x)
{
        if (!n) return create_node(x);
        if (x < n->x) {
                n->L = insert_node(n->L, x);
        } else if (x > n->x) {
                n->R = insert_node(n->R, x);
        }
        update_node(n);
        return n;
}

void bs_put(BST *ptree, int x)
{
        if (!ptree) return;
        ptree->root = insert_node(ptree->root, x);
}

Elm *bs_get(const BST *ptree, int x)
{
        if (!ptree) return NULL;
        Elm *curr = ptree->root;
        while (curr != NULL) {
                if (x < curr->x) {
                        curr = curr->L;
                } else if (x > curr->x) {
                        curr = curr->R;
                } else {
                        return curr;
                }
        }
        return NULL;
}

static Elm *min_node(Elm *n)
{
        while (n && n->L != NULL) {
                n = n->L;
        }
        return n;
}

static Elm *del_min_node(Elm *n, int *deleted_val)
{
        if (n->L == NULL) {
                if (deleted_val) *deleted_val = n->x;
                Elm *right = n->R;
                free(n);
                return right;
        }
        n->L = del_min_node(n->L, deleted_val);
        update_node(n);
        return n;
}

static Elm *del_node(Elm *n, int x)
{
        if (!n) return NULL;
        if (x < n->x) {
                n->L = del_node(n->L, x);
        } else if (x > n->x) {
                n->R = del_node(n->R, x);
        } else {
                if (!n->L) {
                        Elm *right = n->R;
                        free(n);
                        return right;
                }
                if (!n->R) {
                        Elm *left = n->L;
                        free(n);
                        return left;
                }
                Elm *succ = min_node(n->R);
                n->x = succ->x;
                n->R = del_min_node(n->R, NULL);
        }
        update_node(n);
        return n;
}

void bs_del(BST *ptree, int x)
{
        if (!ptree || !ptree->root) return;
        ptree->root = del_node(ptree->root, x);
}

int bs_delMin(BST *ptree)
{
        if (!ptree || !ptree->root) return 0;
        int val = 0;
        ptree->root = del_min_node(ptree->root, &val);
        return val;
}

static void inorder_node(const Elm *n)
{
        if (!n) return;
        inorder_node(n->L);
        printf("%d %d %d\n", n->x, n->len, n->height);
        inorder_node(n->R);
}

void bs_inorder(const BST *ptree)
{
        if (!ptree) return;
        inorder_node(ptree->root);
}

static int rank_node(const Elm *n, int x)
{
        if (!n) return 0;
        if (x < n->x) {
                return rank_node(n->L, x);
        } else if (x > n->x) {
                return node_len(n->L) + 1 + rank_node(n->R, x);
        } else {
                return node_len(n->L) + 1;
        }
}

int bs_rank(const BST *ptree, int x)
{
        if (!ptree) return 0;
        return rank_node(ptree->root, x);
}

int bs_size(const BST *ptree, int x)
{
        Elm *n = bs_get(ptree, x);
        return n ? n->len : -1;
}

static Elm *floor_node(Elm *n, int x)
{
        if (!n) return NULL;
        if (x == n->x) return n;
        if (x < n->x) return floor_node(n->L, x);
        Elm *right = floor_node(n->R, x);
        return right ? right : n;
}

Elm *bs_floor(const BST *ptree, int x)
{
        if (!ptree) return NULL;
        return floor_node(ptree->root, x);
}

static Elm *ceil_node(Elm *n, int x)
{
        if (!n) return NULL;
        if (x == n->x) return n;
        if (x > n->x) return ceil_node(n->R, x);
        Elm *left = ceil_node(n->L, x);
        return left ? left : n;
}

Elm *bs_ceiling(const BST *ptree, int x)
{
        if (!ptree) return NULL;
        return ceil_node(ptree->root, x);
}

int bs_height(const BST *ptree, int x)
{
        Elm *n = bs_get(ptree, x);
        return n ? n->height : -1;
}
