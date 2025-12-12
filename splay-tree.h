struct Node {
    Node(int key, Node *parent);

    int key;
    Node *left;
    Node *right;
    Node *parent;
};

class SplayTree {
public:
    SplayTree();

    ~SplayTree();

    void insert(int);

    Node *find(int) const;

    void rotate_left(Node *x);

    void rotate_right(Node *x);

    int splay(Node *);

    int height(const Node *node) const;

    int getHeight() const;

private:
    Node *root;

    void clear(Node *node);

    void rotateLeft(Node *node);

    void rotateRight(Node *node);

    int getHeight(Node *node) const;
};