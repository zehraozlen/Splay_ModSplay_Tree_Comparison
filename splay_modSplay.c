/*Zehra ÖZLEN-Canan PAZARBAÞI / 150122065-150123035*/

#include <stdio.h>
#include <stdlib.h>


 typedef struct Node { /*structure for the tree's nodes*/
    int key;
    int frequency;
    struct Node* left; /*pointers of the key*/
    struct Node* right;
    struct Node* parent;
     } Node;

    int comparisonsSplay = 0; /*globalvariables to calculate the comparisons and rotations both trees*/
    int rotationsSplay = 0;
    int comparisonsModSplay = 0;
    int rotationsModSplay = 0; 
	
	Node* createNode(int key) { /*method for creation a new node*/
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed");
        exit(0);
    }
    newNode->key = key;
    newNode->frequency = 0;
    newNode->left = newNode->right = newNode->parent = NULL;
    return newNode;
}

void rightRotate(Node** root, Node* x, int* rotations) { /*perform the right rotations*/
    Node* y = x->left; /*create a node y*/
    x->left = y->right; 
    if (y->right)
        y->right->parent = x;
    y->parent = x->parent;
    if (!x->parent)
        *root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;

    y->right = x;
    x->parent = y;
    (*rotations)++;
}

void leftRotate(Node** root, Node* x, int* rotations) {/*perform the left rotations*/
    Node* y = x->right;
    x->right = y->left;
    if (y->left)
        y->left->parent = x;
    y->parent = x->parent;
    if (!x->parent)
        *root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;

    y->left = x;
    x->parent = y;
    (*rotations)++;
}
/*move the node x to the root*/
void splay(Node** root, Node* x, int* rotations) { /*perform the splay operations*/
    while (x->parent) {
    	/*Zig case(1 time unit)*/
        if (!x->parent->parent) {  /*if stat. checks if the added x has a grandparent*/
            if (x->parent->left == x)
                rightRotate(root, x->parent, rotations); /*make the right rot. if the x is less than root*/
            else /*else make the left rot.*/
                leftRotate(root, x->parent, rotations);
        } 
		else if (x->parent->left == x && x->parent->parent->left == x->parent) {  /*ZigZig case for right rotation(2 time units)*/
            rightRotate(root, x->parent->parent, rotations);
            rightRotate(root, x->parent, rotations);
        } 
		else if (x->parent->right == x && x->parent->parent->right == x->parent) {  /*ZigZig case for left rotations(2 time units)*/
            leftRotate(root, x->parent->parent, rotations);
            leftRotate(root, x->parent, rotations);
        } 
		else if (x->parent->left == x && x->parent->parent->right == x->parent) {  /*ZigZag case(Right-Left)(2 time units*/
            rightRotate(root, x->parent, rotations);
            leftRotate(root, x->parent, rotations);
        } 
		else { 
            leftRotate(root, x->parent, rotations); /*ZigZag case(Left-Right)(2 time units)*/
            rightRotate(root, x->parent, rotations);
        }
    }
}

Node* insert(Node** root, int key, int* comparisons) {/*insertion method to insert a key into splay tree*/
    Node* parent = NULL;
    Node* current = *root;

    while (current) {
        parent = current;
        (*comparisons)++;
        if (key == current->key) {/*if key is already exists, increase freq*/
            current->frequency++;
            return current;
        } else if (key < current->key) {/*traverse the left side of the tree*/
            current = current->left;
        } else {
            current = current->right;/*traverse the right side of the tree*/
        }
    }

    Node* newNode = createNode(key);
    newNode->parent = parent;
    
    if (parent==NULL) /*if there is no parent set the root as newnode*/
        *root = newNode;
    else if (key < parent->key) /*if the adding key is less than its parent move to left side*/
        parent->left = newNode;
    else /*else move tot the right side*/
        parent->right = newNode;
		return newNode;
}

Node* findHighestFrequency(Node* root) {/*finding the highest freq node*/
    if (root==NULL) 
	return NULL;

    Node* maxNode = root;/*adjust the maxnode as the root*/
    Node* leftMax = findHighestFrequency(root->left);
    Node* rightMax = findHighestFrequency(root->right);

    if (leftMax && leftMax->frequency > maxNode->frequency)/*comparing with the children*/
        maxNode = leftMax;/*updating the maxNode according to the if statement*/
    if (rightMax && rightMax->frequency > maxNode->frequency)
        maxNode = rightMax;
		return maxNode;
}

void readFile(const char* filename, Node** splayTree, Node** modSplayTree) { /*read the input file*/
    FILE* file = fopen(filename, "r");/*file reading operation*/
    if (file==NULL) {
        printf("Failed to open file\n");
        exit(0);
    }

    int key; /*initialize the key value*/
    while (fscanf(file, "%d", &key) != EOF) { /*processing the file and operating the both trees*/
        Node* splayNode = insert(splayTree, key, &comparisonsSplay); /*create the splaynode*/
        splay(splayTree, splayNode, &rotationsSplay);

        Node* modSplayNode = insert(modSplayTree, key, &comparisonsModSplay);/*create the modsplay node*/
        Node* highestFreqNode = findHighestFrequency(*modSplayTree);/*for modesplay tree we need to find the highest freq node*/
        if (highestFreqNode == modSplayNode) {
            splay(modSplayTree, modSplayNode, &rotationsModSplay);
        }
    }
    fclose(file);
}

void preOrderSplay(Node* root) {/*traversing preorder the splay tree*/
    if (root) {
        printf("%d ", root->key); /*NLR*/
        preOrderSplay(root->left);
        preOrderSplay(root->right);
    }
}

preOrderModSplay(Node* root){/*traversing preorder the mod-splay tree*/
	if(root){ /*NLR*/
		printf("(%d,%d) ", root->key,root->frequency);
		preOrderModSplay(root->left);
		preOrderModSplay(root->right);
		
	}
}

int main() {
    Node* splayTree = NULL; /*create the root as null*/
    Node* modSplayTree = NULL;

    readFile("input.txt", &splayTree, &modSplayTree);
    /*display on the screen*/
    printf("SPLAY TREE \nTree(pre-order traversal): ");
    preOrderSplay(splayTree);
    printf("\nCost: %d comparisons + %d rotations = %d\n",comparisonsSplay, rotationsSplay, comparisonsSplay + rotationsSplay);
    printf("\nMOD-SPLAY TREE \nTree(pre-order traversal): ");
    preOrderModSplay(modSplayTree);
    printf("\nCost: %d comparisons + %d rotations = %d\n",comparisonsModSplay, rotationsModSplay, comparisonsModSplay + rotationsModSplay);

    return 0;
}

