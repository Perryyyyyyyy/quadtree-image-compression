#include "Quad.c"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
/*
 * This file tests functions from Quad.c
 *
 * test1: tests new_Quad()
 * test2, test5: tests BST_insert()
 * test3, test4: tests BST_search()
 * test6, test7: tests BST_delete()
 * test8, test9: tests delete_BST()
 * the rest: too lazy to write, just test them
 */

void test1() {
    printf("Running test1()...\n");

    int tx = 10, ty = 5, w = 20, h = 15, wsplit = 1, sx = 100;
    Quad *q = new_Quad(tx, ty, w, h, wsplit, sx);

    if (q == NULL) {
        printf("❌ new_Quad returned NULL\n");
        return;
    }

    printf("✅ Quad successfully created\n");

    printf("Expected tx: %d, Actual: %d\n", tx, q->tx);
    printf("Expected ty: %d, Actual: %d\n", ty, q->ty);
    printf("Expected w : %d, Actual: %d\n", w, q->w);
    printf("Expected h : %d, Actual: %d\n", h, q->h);
    printf("Expected sx: %d, Actual: %d\n", sx, q->sx);
    printf("Expected wsplit: %d, Actual: %d\n", wsplit, q->wsplit);

    int expected_key = tx + (ty * sx);
    printf("Expected key: %d, Actual: %d\n", expected_key, q->key);

    printf("Expected left: NULL, Actual: %s\n",
           q->left == NULL ? "NULL" : "NOT NULL");
    printf("Expected right: NULL, Actual: %s\n",
           q->right == NULL ? "NULL" : "NOT NULL");

    free(q); // Always free memory after you're done!
}

void test2() {
    printf("\nRunning test2()...\n");

    // Create an empty BST
    Quad *root = NULL;

    // Insert Quads with different (tx, ty) to ensure unique keys
    root = BST_insert(root, new_Quad(1, 1, 10, 10, 1, 100)); // key = 101
    root = BST_insert(root, new_Quad(0, 0, 10, 10, 0, 100)); // key = 0
    root = BST_insert(root, new_Quad(2, 1, 10, 10, 1, 100)); // key = 102
    root = BST_insert(root, new_Quad(1, 0, 10, 10, 0, 100)); // key = 1
    root = BST_insert(root, new_Quad(1, 1, 20, 20, 0, 100)); // key = 101

    // Print BST in in-order (keys should be in sorted order)
    printf("In-order traversal (sorted keys):\n");
    BST_inorder(root, 0);

    // Clean up
    root = delete_BST(root);
}

void test3() {
    Quad *root = NULL;

    // Insert several nodes into the BST
    root = BST_insert(root, new_Quad(0, 0, 4, 100, 100, 4)); // key = 0
    root = BST_insert(root, new_Quad(1, 0, 4, 100, 100, 4)); // key = 1
    root = BST_insert(root, new_Quad(2, 0, 4, 100, 100, 4)); // key = 2
    root = BST_insert(root, new_Quad(0, 1, 4, 100, 100, 4)); // key = 4

    // Search for (1,0) - should exist
    Quad *result = BST_search(root, 1, 0);
    if (result == NULL || result->tx != 1 || result->ty != 0) {
        printf("❌ ERROR: Search (1,0) failed or returned wrong node\n");
    } else {
        printf("✅ Search (1,0): Found Quad with key=%d\n", result->key);
    }

    // Search for (0,1) - should exist
    result = BST_search(root, 0, 1);
    if (result == NULL || result->tx != 0 || result->ty != 1) {
        printf("❌ ERROR: Search (0,1) failed or returned wrong node\n");
    } else {
        printf("✅ Search (0,1): Found Quad with key=%d\n", result->key);
    }

    // Search for (3,3) - should NOT exist
    result = BST_search(root, 3, 3);
    if (result != NULL) {
        printf("❌ ERROR: Search (3,3) should not have found a node, but got "
               "key=%d\n",
               result->key);
    } else {
        printf("✅ Search (3,3): Correctly not found\n");
    }
}

void test4() {
    printf("\n🔍 Running test4() - Edge Cases for BST_search\n");

    Quad *root = NULL;
    int sx = 10; // image width (large enough for varied keys)

    // 🔹 Edge case 1: Search in empty tree
    Quad *result = BST_search(NULL, 5, 5);
    if (result == NULL) {
        printf("✅ Search in empty tree: Correctly returned NULL\n");
    } else {
        printf("❌ ERROR: Search in empty tree should return NULL\n");
    }

    // 🔹 Insert multiple nodes
    root = BST_insert(root, new_Quad(0, 0, sx, 100, 0, sx)); // key = 0
    root = BST_insert(root, new_Quad(9, 0, sx, 100, 0, sx)); // key = 9
    root = BST_insert(root, new_Quad(0, 9, sx, 100, 0, sx)); // key = 90
    root = BST_insert(root, new_Quad(5, 5, sx, 100, 0, sx)); // key = 55
    root = BST_insert(root, new_Quad(3, 8, sx, 100, 0, sx)); // key = 83

    // 🔹 Search minimum key
    result = BST_search(root, 0, 0);
    if (result && result->key == 0) {
        printf("✅ Search min key (0,0): Found key=%d\n", result->key);
    } else {
        printf("❌ ERROR: Search min key (0,0) failed\n");
    }

    // 🔹 Search maximum key
    result = BST_search(root, 0, 9);
    if (result && result->key == 90) {
        printf("✅ Search max key (0,9): Found key=%d\n", result->key);
    } else {
        printf("❌ ERROR: Search max key (0,9) failed\n");
    }

    // 🔹 Search deep right subtree
    result = BST_search(root, 5, 5);
    if (result && result->key == 55) {
        printf("✅ Deep right search (5,5): Found key=%d\n", result->key);
    } else {
        printf("❌ ERROR: Deep right search (5,5) failed\n");
    }

    // 🔹 Search deep left subtree
    result = BST_search(root, 3, 8);
    if (result && result->key == 83) {
        printf("✅ Deep left search (3,8): Found key=%d\n", result->key);
    } else {
        printf("❌ ERROR: Deep left search (3,8) failed\n");
    }

    // 🔹 Search for non-existent but close key
    result = BST_search(root, 4, 8); // key = 84, not in tree
    if (result == NULL) {
        printf("✅ Search (4,8): Correctly not found\n");
    } else {
        printf("❌ ERROR: Search (4,8) should not be found, got key=%d\n",
               result->key);
    }

    // 🔹 Search for key that would be a duplicate
    result = BST_search(root, 9, 0); // inserted earlier
    if (result && result->key == 9) {
        printf("✅ Duplicate location check (9,0): Found key=%d\n",
               result->key);
    } else {
        printf("❌ ERROR: Search (9,0) failed\n");
    }
}

void test5() {
    printf("\n🧪 Running test5() - Edge Cases for BST_insert\n");

    Quad *root = NULL;
    int sx = 5;

    // Insert into empty tree
    Quad *node1 = new_Quad(1, 1, 100, 100, 0, sx); // key = 1 + 1*5 = 6
    root = BST_insert(root, node1);
    if (root == node1) {
        printf("✅ Insert into empty tree: Success (key=%d)\n", root->key);
    } else {
        printf("❌ ERROR: Insert into empty tree failed\n");
    }

    // Insert duplicate node (same key)
    Quad *dup = new_Quad(1, 1, 50, 50, 1, sx); // same (tx,ty,sx) → key = 6
    root = BST_insert(root, dup); // Should print duplicate warning and ignore
    // Check that root didn't change
    if (root == node1) {
        printf("✅ Duplicate insertion prevented as expected\n");
    } else {
        printf("❌ ERROR: Duplicate insertion altered tree\n");
    }

    // Insert nodes causing left and right branches
    Quad *node2 =
        new_Quad(0, 1, 100, 100, 0, sx); // key = 0 + 1*5 = 5 < 6, goes left
    Quad *node3 =
        new_Quad(2, 1, 100, 100, 0, sx); // key = 2 + 1*5 = 7 > 6, goes right
    root = BST_insert(root, node2);
    root = BST_insert(root, node3);

    // Check if left and right children are set
    if (root->left == node2 && root->right == node3) {
        printf("✅ Insertions to left and right children successful\n");
    } else {
        printf("❌ ERROR: Left/right child insertion incorrect\n");
    }

    // Optional: Inorder print to confirm structure
    printf("\nInorder traversal after insertions:\n");
    BST_inorder(root, 0);
}

void test6() {
    printf("\n🧪 Running test6() - Edge Cases for BST_delete\n");

    Quad *root = NULL;
    int sx = 5;

    // Build tree for testing deletions:
    // Insert nodes with keys:
    // (1,1) key=6 (root)
    // (0,1) key=5 (left child)
    // (2,1) key=7 (right child)
    // (2,0) key=2 (left child of right child)
    root = BST_insert(root, new_Quad(1, 1, 100, 100, 0, sx)); // key 6
    root = BST_insert(root, new_Quad(0, 1, 100, 100, 0, sx)); // key 5
    root = BST_insert(root, new_Quad(2, 1, 100, 100, 0, sx)); // key 7
    root = BST_insert(root, new_Quad(2, 0, 100, 100, 0, sx)); // key 2

    printf("Initial tree inorder:\n");
    BST_inorder(root, 0);

    // Delete from empty tree
    Quad *empty_root = NULL;
    empty_root = BST_delete(empty_root, 0, 0);
    if (empty_root == NULL) {
        printf("✅ Delete from empty tree handled correctly\n");
    } else {
        printf("❌ ERROR: Delete from empty tree failed\n");
    }

    // Delete leaf node (2,0) key=2
    root = BST_delete(root, 2, 0);
    printf("\nAfter deleting leaf node (2,0):\n");
    BST_inorder(root, 0);

    // Delete node with one child (0,1) key=5
    // (After deleting (2,0), (0,1) is leaf or one-child depending on tree)
    root = BST_delete(root, 0, 1);
    printf("\nAfter deleting node with one child (0,1):\n");
    BST_inorder(root, 0);

    // Delete node with two children (1,1) key=6 (root node)
    root = BST_delete(root, 1, 1);
    printf("\nAfter deleting node with two children (1,1) (root):\n");
    BST_inorder(root, 0);

    // Try deleting non-existent node (9,9)
    Quad *old_root = root;
    root = BST_delete(root, 9, 9);
    if (root == old_root) {
        printf("\n✅ Deleting non-existent node (9,9) did not change tree\n");
    } else {
        printf("\n❌ ERROR: Deleting non-existent node (9,9) changed tree\n");
    }
}

void test7() {
    printf("\n🧪 Running test7() - More Edge Cases for BST_delete\n");

    Quad *root = NULL;
    int sx = 10;

    // Insert single node (only node in tree)
    root = BST_insert(root, new_Quad(0, 0, 10, 10, 0, sx)); // key=0
    printf("Tree with only root node:\n");
    BST_inorder(root, 0);

    // Delete the only node
    root = BST_delete(root, 0, 0);
    if (root == NULL) {
        printf("✅ Successfully deleted the only node in the tree\n");
    } else {
        printf("❌ ERROR: Tree should be empty after deleting only node\n");
    }

    // Insert nodes to test root with only left child
    root = BST_insert(root, new_Quad(2, 0, 10, 10, 0, sx)); // key=2
    root =
        BST_insert(root, new_Quad(1, 0, 10, 10, 0, sx)); // key=1 (left child)
    printf("\nTree before deleting root with only left child:\n");
    BST_inorder(root, 0);

    // Delete root (key=2), only left child remains
    root = BST_delete(root, 2, 0);
    printf("\nAfter deleting root with only left child:\n");
    BST_inorder(root, 0);

    // Insert nodes to test root with only right child
    root =
        BST_insert(root, new_Quad(3, 0, 10, 10, 0, sx)); // key=3 (right child)
    printf("\nTree before deleting root with only right child:\n");
    BST_inorder(root, 0);

    // Delete root (key=1), only right child remains
    root = BST_delete(root, 1, 0);
    printf("\nAfter deleting root with only right child:\n");
    BST_inorder(root, 0);

    // Insert nodes where successor is immediate right child
    root =
        BST_insert(root, new_Quad(4, 0, 10, 10, 0, sx)); // key=4 (right child)
    root = BST_insert(
        root, new_Quad(5, 0, 10, 10, 0, sx)); // key=5 (right-right child)
    printf("\nTree before deleting node with immediate successor as right "
           "child:\n");
    BST_inorder(root, 0);

    // Delete node with key=4; successor is immediate right child (5)
    root = BST_delete(root, 4, 0);
    printf(
        "\nAfter deleting node (4,0) with immediate right child successor:\n");
    BST_inorder(root, 0);

    // Insert node where successor is deeper right subtree
    root = BST_insert(root, new_Quad(6, 1, 10, 10, 0, sx)); // key=16 (6 + 1*10)
    root =
        BST_insert(root, new_Quad(7, 1, 10, 10, 0, sx)); // key=17 (successor)
    root = BST_insert(root, new_Quad(8, 1, 10, 10, 0, sx)); // key=18
    printf("\nTree before deleting node with successor deeper in right "
           "subtree:\n");
    BST_inorder(root, 0);

    // Delete node with key=16; successor should be key=17 (deeper node)
    root = BST_delete(root, 6, 1);
    printf("\nAfter deleting node (6,1) with successor deeper in right "
           "subtree:\n");
    BST_inorder(root, 0);

    // Delete repeatedly until empty
    int keys_to_delete[][2] = {{5, 0}, {3, 0}, {7, 1}, {8, 1}};
    for (int i = 0; i < 4; i++) {
        root = BST_delete(root, keys_to_delete[i][0], keys_to_delete[i][1]);
    }
    if (root == NULL) {
        printf("\n✅ Successfully deleted all nodes, tree is now empty\n");
    } else {
        printf("\n❌ ERROR: Tree should be empty after deleting all nodes\n");
    }

    // Try deleting non-existent node
    root = BST_delete(root, 100, 100);
    printf(
        "\nAttempted delete on empty tree for non-existent node (100,100)\n");
    if (root == NULL) {
        printf("✅ Delete on empty tree for non-existent node handled "
               "gracefully\n");
    } else {
        printf("❌ ERROR: Tree changed unexpectedly\n");
    }

    // Insert nodes with same tx but different ty (test key uniqueness)
    root = BST_insert(root, new_Quad(1, 1, 10, 10, 0, sx)); // key=11
    root = BST_insert(root, new_Quad(1, 2, 10, 10, 0, sx)); // key=21
    root = BST_insert(root, new_Quad(1, 3, 10, 10, 0, sx)); // key=31
    printf("\nTree with same tx but different ty (keys 11,21,31):\n");
    BST_inorder(root, 0);

    // Delete middle node (1,2)
    root = BST_delete(root, 1, 2);
    printf(
        "\nAfter deleting middle node with same tx but different ty (1,2):\n");
    BST_inorder(root, 0);
}

void test8() {
    printf("\n🧪 Running test8() - Testing delete_BST function\n");

    int sx = 10;
    Quad *root = NULL;

    // Insert multiple nodes
    root = BST_insert(root, new_Quad(1, 1, 10, 10, 0, sx));
    root = BST_insert(root, new_Quad(0, 0, 10, 10, 0, sx));
    root = BST_insert(root, new_Quad(2, 2, 10, 10, 0, sx));

    printf("Tree before deleting entire BST:\n");
    BST_inorder(root, 0);

    // Delete entire BST
    root = delete_BST(root);

    if (root == NULL) {
        printf("✅ delete_BST successfully deleted the entire tree and "
               "returned NULL\n");
    } else {
        printf(
            "❌ ERROR: delete_BST did not return NULL after deleting tree\n");
    }
}

// Helper function: checks if tree is fully freed (all pointers NULL)
bool check_all_null(Quad **node_ptr) {
    if (node_ptr == NULL || *node_ptr == NULL) {
        return true;
    }
    // If any node still exists, false
    return false;
}

void test9() {
    printf("\n🧪 Running test9() - Edge Cases & pointer NULL check for "
           "delete_BST\n");

    int sx = 10;
    Quad *root = NULL;

    // Case 1: Delete empty tree
    root = delete_BST(root);
    if (root == NULL) {
        printf("✅ delete_BST on empty tree returns NULL\n");
    } else {
        printf("❌ ERROR: delete_BST on empty tree did not return NULL\n");
    }

    // Case 2: Tree with one node
    root = BST_insert(root, new_Quad(0, 0, 10, 10, 0, sx));
    printf("Tree with single node before deletion:\n");
    BST_inorder(root, 0);
    root = delete_BST(root);
    if (root == NULL) {
        printf("✅ delete_BST successfully deleted single-node tree\n");
    } else {
        printf(
            "❌ ERROR: delete_BST did not delete single-node tree properly\n");
    }

    // Case 3: Tree with multiple nodes
    root = BST_insert(root, new_Quad(1, 1, 10, 10, 0, sx));
    root = BST_insert(root, new_Quad(0, 0, 10, 10, 0, sx));
    root = BST_insert(root, new_Quad(2, 2, 10, 10, 0, sx));
    printf("Tree with multiple nodes before deletion:\n");
    BST_inorder(root, 0);

    // Save pointers to nodes (simulate external references)
    Quad *node1 = root->left;
    Quad *node2 = root;
    Quad *node3 = root->right;

    root = delete_BST(root);

    // Now check if saved node pointers still point to valid nodes (should not)
    if (node1 == NULL && node2 == NULL && node3 == NULL) {
        // Highly unlikely, because we freed nodes but external pointers still
        // hold addresses, so just print a warning and do a more robust check
        // below
        printf("⚠️ External node pointers are NULL (unexpected)\n");
    } else {
        // After free, pointers are dangling, so cannot expect NULL.
        // Instead, we'll rely on valgrind or similar tools to catch memory
        // errors.
        printf("⚠️ External node pointers exist but point to freed memory "
               "(dangling pointers).\n");
        printf("Use valgrind or similar tools to check for invalid memory "
               "accesses.\n");
    }

    if (root == NULL) {
        printf("✅ delete_BST successfully deleted multi-node tree\n");
    } else {
        printf(
            "❌ ERROR: delete_BST did not delete multi-node tree properly\n");
    }
}

void test10() {
    printf("Running test10(): get_colour()\n");

    // Case 1: 2x2 image, quad is entire image
    Image *im1 = newImage(2, 2);
    im1->data[0] = 10;
    im1->data[1] = 20;
    im1->data[2] = 30;
    im1->data[3] = 40;

    Quad q1 = {.tx = 0, .ty = 0, .w = 2, .h = 2, .sx = im1->sx};
    int colour1 = get_colour(im1, &q1);
    printf("Test 1 (avg 10,20,30,40): expected 25, got %d\n", colour1);

    // Case 2: Quad covering just one pixel
    Quad q2 = {.tx = 1, .ty = 0, .w = 1, .h = 1, .sx = im1->sx};
    int colour2 = get_colour(im1, &q2);
    printf("Test 2 (one pixel value 20): expected 20, got %d\n", colour2);

    // Case 3: Quad starting at offset (1,1), value = 40
    Quad q3 = {.tx = 1, .ty = 1, .w = 1, .h = 1, .sx = im1->sx};
    int colour3 = get_colour(im1, &q3);
    printf("Test 3 (one pixel value 40): expected 40, got %d\n", colour3);

    // Case 4: All pixels same value
    Image *im2 = newImage(3, 3);
    for (int i = 0; i < 9; i++)
        im2->data[i] = 77;

    Quad q4 = {.tx = 0, .ty = 0, .w = 3, .h = 3, .sx = im2->sx};
    int colour4 = get_colour(im2, &q4);
    printf("Test 4 (all pixels 77): expected 77, got %d\n", colour4);

    // Case 5: Partial middle quad
    im2->data[0] = 0;
    im2->data[1] = 10;
    im2->data[2] = 20;
    im2->data[3] = 30;
    im2->data[4] = 40;
    im2->data[5] = 50;
    im2->data[6] = 60;
    im2->data[7] = 70;
    im2->data[8] = 80;

    Quad q5 = {.tx = 1, .ty = 1, .w = 2, .h = 2, .sx = im2->sx};
    // Values: (1,1)=40, (2,1)=50, (1,2)=70, (2,2)=80 → avg = (40+50+70+80)/4 =
    // 60
    int colour5 = get_colour(im2, &q5);
    printf("Test 5 (2x2 block): expected 60, got %d\n", colour5);

    deleteImage(im1);
    deleteImage(im2);
    printf("All test10() cases finished.\n\n");
}

void test11() {
    printf("Running test11 (error detection in get_colour)...\n");

    Image *im = newImage(4, 4); // 4x4 image

    // Fill it with known unique values for each pixel: data[y][x] = y * 10 + x
    // So:
    // 00 01 02 03
    // 10 11 12 13
    // 20 21 22 23
    // 30 31 32 33

    for (int y = 0; y < im->sy; y++) {
        for (int x = 0; x < im->sx; x++) {
            im->data[x + y * im->sx] = y * 10 + x;
        }
    }

    // Define a 3x1 quad starting at (1,1)
    Quad q = {
        .tx = 1,
        .ty = 1,
        .w = 3,
        .h = 1,
        .sx = im->sx // must match image's width
    };

    // Expected pixels accessed: (1,1), (2,1), (3,1)
    // Values: 11, 12, 13
    // Average = (11+12+13)/3 = 12

    int color = get_colour(im, &q);
    printf("Expected average = 12, got = %d\n", color);
    if (color != 12) {
        printf("❌ Test failed: wrong pixels accessed due to x/y mismatch.\n");
    } else {
        printf("✅ Test passed\n");
    }

    deleteImage(im);
}

void test12() {
    printf("Running test12 (testing similar)...\n");

    Image *im = newImage(4, 4); // 4x4 image

    // Fill with 50 everywhere (Case 1)
    for (int i = 0; i < 16; i++)
        im->data[i] = 50;

    Quad q1 = {.tx = 0, .ty = 0, .w = 4, .h = 4, .sx = im->sx};
    int res1 = similar(im, &q1, 0);
    printf("Case 1 (uniform pixels, t=0): expected 1, got %d\n", res1);

    // Case 2: small variation within threshold
    im->data[0] = 50;
    im->data[1] = 52;
    im->data[2] = 54;
    im->data[3] = 51;
    Quad q2 = {.tx = 0, .ty = 0, .w = 4, .h = 1, .sx = im->sx};
    int res2 = similar(im, &q2, 5);
    printf("Case 2 (within threshold): expected 1, got %d\n", res2);

    // Case 3: exceeds threshold
    im->data[0] = 50;
    im->data[1] = 52;
    im->data[2] = 99; // big jump
    im->data[3] = 51;
    int res3 = similar(im, &q2, 5);
    printf("Case 3 (exceeds threshold): expected 0, got %d\n", res3);

    // Case 4: single pixel
    Quad q3 = {.tx = 1, .ty = 1, .w = 1, .h = 1, .sx = im->sx};
    int res4 = similar(im, &q3, 0);
    printf("Case 4 (1x1 quad): expected 1, got %d\n", res4);

    // Case 5: threshold 0, all same
    im->data[5] = 77;
    im->data[6] = 77;
    im->data[9] = 77;
    im->data[10] = 77;
    Quad q4 = {.tx = 1, .ty = 1, .w = 2, .h = 2, .sx = im->sx};
    int res5 = similar(im, &q4, 0);
    printf("Case 5 (same, t=0): expected 1, got %d\n", res5);

    // Case 6: threshold 0, different
    im->data[9] = 78;
    int res6 = similar(im, &q4, 0);
    printf("Case 6 (t=0, one diff): expected 0, got %d\n", res6);

    deleteImage(im);
}

void test13() {
    printf("Running test13 (testing similar_fixed)...\n");

    Image *im = newImage(4, 4);
    // Fill image with all 50s
    for (int i = 0; i < 16; i++) {
        im->data[i] = 50;
    }

    // Case 1: Uniform region, t = 0 → should return 1
    Quad q1 = {0, 0, 2, 2, 4};
    printf("Case 1 (uniform pixels, t=0): expected 1, got %d\n",
           similar(im, &q1, 0));

    // Case 2: Within threshold
    im->data[0] = 52; // small deviation
    printf("Case 2 (within threshold): expected 1, got %d\n",
           similar(im, &q1, 3));

    // Case 3: Exceeds threshold
    im->data[1] = 90; // large deviation
    printf("Case 3 (exceeds threshold): expected 0, got %d\n",
           similar(im, &q1, 3));

    // Case 4: 1x1 quad → always similar
    Quad q4 = {2, 2, 1, 1, 4};
    printf("Case 4 (1x1 quad): expected 1, got %d\n", similar(im, &q4, 0));

    // Case 5: Full image, identical values, t=0
    for (int i = 0; i < 16; i++)
        im->data[i] = 100;
    Quad q5 = {0, 0, 4, 4, 4};
    printf("Case 5 (same, t=0): expected 1, got %d\n", similar(im, &q5, 0));

    // Case 6: t = 0, single differing pixel
    im->data[15] = 101;
    printf("Case 6 (t=0, one diff): expected 0, got %d\n", similar(im, &q5, 0));

    deleteImage(im);
}

void test14() {
    Image *im = newImage(256, 256);

    for (int i = 0; i < 256; i++) {
        for (int j = 0; j < 256; j++) {
            im->data[j + i * 256] = (i * j) % 256;
        }
    }

    imageOutput(im, "test14.pgm");

    printf("BST without splitting: \n");
    Quad *root = new_Quad(0, 0, 128, 128, 0, 256);
    BST_insert(root, new_Quad(0, 128, 128, 128, 1, 256));
    BST_insert(root, new_Quad(128, 0, 128, 128, 1, 256));
    BST_insert(root, new_Quad(128, 128, 128, 128, 0, 256));

    BST_inorder(root, 0);

    printf("__DOING THE MAGIC with split_tree__\n");
    root = split_tree(im, root, 128);

    printf("BST after splitting: \n");
    BST_inorder(root, 0);

    imageOutput(im, "test14-out.pgm");
    return;
}

void test15() {
    /* ------------------------------------------------------------------ *
     *  IMAGE: 260 × 260  (deliberately odd in the Y direction)            *
     *                                                                   *
     *  ┌─────────────┬─────────────┐                                     *
     *  │  50 (solid) │ 100 (solid) │   <─ similar → NO split             *
     *  ├─────────────┼─────────────┤                                     *
     *  │ 150 (solid) │  gradient   │   <─ NOT similar → split once       *
     *  │             │ (i+j) % 256 │                                     *
     *  └─────────────┴─────────────┘                                     *
     * ------------------------------------------------------------------ */
    const int SX = 260, SY = 260; /* square image, odd height   */
    Image *im = newImage(SX, SY);

    for (int y = 0; y < SY; y++) {
        for (int x = 0; x < SX; x++) {

            if (y < 130 && x < 130)
                im->data[x + y * SX] = 50; /* TL */
            else if (y < 130 && x >= 130)
                im->data[x + y * SX] = 100; /* TR */
            else if (y >= 130 && x < 130)
                im->data[x + y * SX] = 150; /* BL */
            else
                im->data[x + y * SX] = (x + y) % 256; /* BR (hetero) */
        }
    }
    imageOutput(im, "test15.pgm");

    /* ------------------------------------------------------------------ *
     *  BUILD INITIAL BST: four 130×130 quads (keys: 0, 130, 33800, 33930) *
     * ------------------------------------------------------------------ */
    printf("\n==========  test15(): BST BEFORE splitting  ==========\n");
    Quad *root = new_Quad(0, 0, 130, 130, 0, SX);          /* TL */
    BST_insert(root, new_Quad(130, 0, 130, 130, 1, SX));   /* TR */
    BST_insert(root, new_Quad(0, 130, 130, 130, 1, SX));   /* BL */
    BST_insert(root, new_Quad(130, 130, 130, 130, 0, SX)); /* BR */
    BST_inorder(root, 0);

    /* ------------------------------------------------------------------ *
     *  SPLIT only the heterogeneous BR quad (threshold 20)               *
     * ------------------------------------------------------------------ */
    printf("\n__ running split_tree (threshold = 20) __\n");
    root = split_tree(im, root, 20);

    printf("\n==========  BST AFTER splitting  ==========\n");
    BST_inorder(root, 0);

    imageOutput(im, "test15-out.pgm");

    /* expected: 5 nodes, keys in-order
       0 , 130 , 33800 , 33930 , (new) 33960
       where the new quad is (130,195) 130×65  (height was odd → +1 branch) */
}

void    test16() {
    printf("\n==========  test16(): EDGE CASES  ==========\n");

    // --------- 1. Single pixel image (1x1) -----------
    Image *im1 = newImage(1, 1);
    im1->data[0] = 42;
    Quad *root1 = new_Quad(0, 0, 1, 1, 0, 1);
    printf("\n--- 1x1 image ---\n");
    root1 = split_tree(im1, root1, 0);
    BST_inorder(root1, 0); // Should print only one quad

    // --------- 2. 1xN and Nx1 images -----------
    Image *im2 = newImage(1, 5);
    for (int i = 0; i < 5; ++i)
        im2->data[i] = (i % 2) ? 0 : 255;
    Quad *root2 = new_Quad(0, 0, 1, 5, 0, 1);
    printf("\n--- 1x5 image ---\n");
    root2 = split_tree(
        im2, root2,
        0); // Threshold 0: expect split if not all values are the same
    BST_inorder(root2, 0);

    Image *im3 = newImage(6, 1);
    for (int i = 0; i < 6; ++i)
        im3->data[i] = (i % 2) ? 0 : 255;
    Quad *root3 = new_Quad(0, 0, 6, 1, 1, 6);
    printf("\n--- 6x1 image ---\n");
    root3 = split_tree(im3, root3, 0);
    BST_inorder(root3, 0);

    // --------- 3. Large threshold: no splits should occur -----------
    Image *im4 = newImage(4, 4);
    for (int i = 0; i < 16; ++i)
        im4->data[i] = (i % 3) * 80;
    Quad *root4 = new_Quad(0, 0, 4, 4, 0, 4);
    printf("\n--- 4x4 image, threshold=255 (should not split) ---\n");
    root4 = split_tree(im4, root4, 255);
    BST_inorder(root4, 0);

    // --------- 4. Odd size triggers +1 logic -----------
    Image *im5 = newImage(7, 5);
    for (int i = 0; i < 35; ++i)
        im5->data[i] = (i % 2) ? 0 : 255;
    Quad *root5 = new_Quad(0, 0, 7, 5, 0, 7);
    printf(
        "\n--- 7x5 image, threshold=0 (should split, and use +1 logic) ---\n");
    root5 = split_tree(im5, root5, 0);
    BST_inorder(root5, 0);

    // Clean up memory if you want (delete_BST, deleteImage, etc.)
}

void test17() {
    Image *im = newImage(8, 8);
    for (int i = 0; i < 64; i++)
        im->data[i] = 100; // background gray

    // Create two quads: one full (border), one inside
    Quad *root = new_Quad(0, 0, 8, 8, 0, 8);      // Covers whole image
    BST_insert(root, new_Quad(2, 2, 4, 4, 1, 8)); // A box inside

    // Draw outline with color 255 (white)
    drawOutline(im, root, 255);

    imageOutput(im, "test17-outline.pgm");

    printf(
        "Check the image visually! Did all edges get outlined? Did you get "
        "out-of-bounds errors? Did inside box outline disappear at corners?\n");
}

/*****************  test18: 2×2 image, threshold 0  *****************/
void test18() {
    printf("\n==========  test18(): should split into two 1×? quads  "
           "==========\n");

    /* ------------------------------------------------------------------ *
     *  Image 2×2                                                         *
     *      (0,0)=10   (1,0)=200                                          *
     *      (0,1)=10   (1,1)=200                                          *
     *  With threshold‑0 the min/max differ in the full quad (190)        *
     *  but each half‑height stripe is uniform, so ONE split is required.  *
     * ------------------------------------------------------------------ */
    Image *im = newImage(2, 2);
    im->data[0] = 10;  // (0,0)
    im->data[1] = 200; // (1,0)
    im->data[2] = 10;  // (0,1)
    im->data[3] = 200; // (1,1)
    imageOutput(im, "test18-in.pgm");

    /* ---- build initial BST: one quad covering whole image ------------- */
    Quad *root = new_Quad(0, 0, 2, 2, 0, 2); // wsplit = 0  → split along height
    printf("\nBST BEFORE split_tree:\n");
    BST_inorder(root, 0);

    /* ---- run one pass of split_tree with threshold 0 ------------------ */
    root = split_tree(im, root, 0);

    printf("\nBST AFTER split_tree (threshold 0):\n");
    BST_inorder(root, 0);
    imageOutput(im, "test18-out.pgm");
}

void test19() {
    printf("\n==========  test19(): clone‑insertion detection  ==========\n");

    /* ---------- 256×256 image, initially all 0 ------------------------ */

    Image *im = newImage(256, 256);
    memset(im->data, 0, 256 * 256); /* now whole image is black    */
    im->data[32 + 32 * 256] = 255;  /* lone bright pixel (0,0 quad)*/

    /* ---------- Build initial 4‑node BST ------------------------------ */
    Quad *root = new_Quad(0, 0, 128, 128, 0, 256);
    BST_insert(root, new_Quad(0, 128, 128, 128, 1, 256));
    BST_insert(root, new_Quad(128, 0, 128, 128, 1, 256));
    BST_insert(root, new_Quad(128, 128, 128, 128, 0, 256));

    Quad *origRoot = root; /* save pointer to the REAL tree */
    imageOutput(im, "test19.pgm");

    /* ---------- One splitting pass ------------------------------------ */
    root = split_tree(im, root, 128);

    /* A split in TL quad creates sibling (0,64,128,64)  key = 16384 */
    Quad *found_orig = BST_search(origRoot, 0, 64);
    Quad *found_new = BST_search(root, 0, 64);

    printf("Search in origRoot  for (0,64): %s\n",
           found_orig ? "FOUND (correct)" : "NOT found");
    printf("Search in splitTree for (0,64): %s\n",
           found_new ? "FOUND" : "NOT found (bug!)");
    imageOutput(im, "test19-out.pgm");
}

void test20() {
    printf("\n==========  test20(): needs two‑level splits ==========\n");

    /* 64×64 black image, but make two bright pixels in DIFFERENT quarters */
    Image *im = newImage(64, 64);
    memset(im->data, 0, 64 * 64); /* all black */
    im->data[8 + 8 * 64] = 255;   /* Q0  */
    im->data[40 + 40 * 64] = 255; /* Q3  */

    /* 4 big quads 32×32, each will split once; TL and BR still heterogeneous
       and therefore need a *second* split */
    Quad *root = new_Quad(0, 0, 32, 32, 0, 64);
    BST_insert(root, new_Quad(0, 32, 32, 32, 1, 64));
    BST_insert(root, new_Quad(32, 0, 32, 32, 1, 64));
    BST_insert(root, new_Quad(32, 32, 32, 32, 0, 64));

    root = split_tree(im, root, 128); /* first pass               */
    root = split_tree(im, root, 128); /* second pass should split
                                         top‑left *again*         */

    /* look for the second‑level sibling of TL quad: (0,16) 32×16 → key = 1024
     */
    Quad *deep = BST_search(root, 0, 16);

    printf("Search for (0,16) after two passes: %s\n",
           deep ? "FOUND (should be)" : "NOT found (bug exposed!)");
}



int main() {
    test1();
    test2();
    test3();
    test4();
    test5();
   
    test6();
    test7();
    test8();

    test9();
    test10();

    return 0;
}