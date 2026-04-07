#include <iostream>
using namespace std;

namespace LIST {
    struct NODE {
        int val;
        NODE* next;
        NODE(int v = 0) : val(v), next(nullptr) {}
    };

    NODE* head = nullptr;
    int len = 0;

    void init() {
        head = nullptr;
        len = 0;
    }

    NODE* move(int i) {
        if (len == 0) return nullptr;
        NODE* cur = head;
        for (int k = 0; k < i; ++k) cur = cur->next;
        return cur;
    }

    void insert(int i, int x) {
        NODE* node = new NODE(x);
        if (len == 0) {
            node->next = node;
            head = node;
            ++len;
            return;
        }
        if (i == 0) {
            NODE* tail = move(len - 1);
            node->next = head;
            tail->next = node;
            head = node;
            ++len;
            return;
        }
        NODE* prev = move(i - 1);
        node->next = prev->next;
        prev->next = node;
        ++len;
    }

    void remove(int i) {
        if (len == 0) return;
        if (len == 1) {
            delete head;
            head = nullptr;
            len = 0;
            return;
        }
        if (i == 0) {
            NODE* tail = move(len - 1);
            NODE* old = head;
            head = head->next;
            tail->next = head;
            delete old;
            --len;
            return;
        }
        NODE* prev = move(i - 1);
        NODE* del = prev->next;
        prev->next = del->next;
        delete del;
        --len;
    }

    void remove_insert(int i) {
        if (len <= 1 || i == len - 1) return;
        if (i == 0) {
            // Rotate left by one: moves current head to tail
            head = head->next;
            return;
        }
        // Save current tail before detaching target to avoid traversal on a shorter ring
        NODE* tail = move(len - 1);
        NODE* prev = move(i - 1);
        NODE* target = prev->next;
        // Detach target from its current position
        prev->next = target->next;
        // Append target to tail
        tail->next = target;
        target->next = head;
    }

    void get_length() {
        cout << len << '\n';
    }

    void query(int i) {
        if (i < 0 || i >= len || len == 0) {
            cout << -1 << '\n';
            return;
        }
        NODE* p = move(i);
        cout << p->val << '\n';
    }

    void get_max() {
        if (len == 0) {
            cout << -1 << '\n';
            return;
        }
        int mx = head->val;
        NODE* cur = head->next;
        for (int k = 1; k < len; ++k) {
            if (cur->val > mx) mx = cur->val;
            cur = cur->next;
        }
        cout << mx << '\n';
    }

    void clear() {
        if (len == 0 || head == nullptr) return;
        NODE* cur = head->next;
        for (int k = 1; k < len; ++k) {
            NODE* tmp = cur;
            cur = cur->next;
            delete tmp;
        }
        delete head;
        head = nullptr;
        len = 0;
    }
}

int n;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> n)) return 0;
    int op, x, p;
    LIST::init();
    for (int _ = 0; _ < n; ++_) {
        cin >> op;
        switch (op) {
            case 0:
                LIST::get_length();
                break;
            case 1:
                cin >> p >> x;
                LIST::insert(p, x);
                break;
            case 2:
                cin >> p;
                LIST::query(p);
                break;
            case 3:
                cin >> p;
                LIST::remove(p);
                break;
            case 4:
                cin >> p;
                LIST::remove_insert(p);
                break;
            case 5:
                LIST::get_max();
                break;
        }
    }
    LIST::clear();
    return 0;
}
