#include <iostream>
#include "include/RedBlackTree.h"

using namespace std;

int main() {
    RedBlackTree<int> tree;
    tree.setShowCases(true);  // Red-Black only: prints every fix-up case (remove this line if you want)

    // Same sorted insertion in every tree: only the structure changes
    for (int item = 1; item <= 7; item++) {
        tree.insert(item);
    }

    cout << "Red-Black tree after inserting 1 to 7:\n";
    tree.print(PrintStrategy::DRAW);

    cout << "In-order: ";
    tree.print(PrintStrategy::IN_ORDER);

    cout << "Size: " << tree.size() << " | Height: " << tree.height() << "\n";
    return 0;
}
