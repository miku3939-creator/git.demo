/*【问题描述】从标准输入中读入n个正整数元素（没有重复元素），构建大根堆，输出大根堆序列，根据初始输入序列进行快速排序，输出第一趟快速排序（以第一个数为分割数）后结果，根据这个结果进行冒泡排序，输出第一趟冒泡结果。

【输入形式】首先输入一个整数n表示元素个数，然后在第二行依次输入n个元素的值，每个元素之间用空格分开，例如：

10

50 35 70 15 40 55 65 20 80 25

【输出形式】输出三行，第一行为大根堆序列，第二行快速排序第一次划分后结果，第三行为第二行进行第一趟冒泡结果。

【样例输入】

10

50 35 70 15 40 55 65 20 80 25

【样例输出】

80 50 70 35 40 55 65 20 15 25

25 35 20 15 40 50 65 55 80 70

15 25 35 20 40 50 55 65 70 80

【样例说明】

输入样例有10个元素，分别为50 35 70 15 40 55 65 20 80 25，顺序存储的二叉树为左图，构建大根堆为右图。

blob.png    blob.png

【评分标准】

*/
#include <iostream>
#include <vector>
using namespace std;

void heap(vector<int>& a, int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < n && a[l] > a[largest]) largest = l;
    if (r < n && a[r] > a[largest]) largest = r;

    if (largest != i) {
        swap(a[i], a[largest]);
        heap(a, n, largest);
    }
}

void buildheap(vector<int>& a) {
    int n = a.size();
    for (int i = n / 2 - 1; i >= 0; i--) {
        heap(a, n, i);
    }
}

int partition(vector<int>& a, int low, int high) {
    int pivot = a[low];
    int i = low, j = high;

    while (i < j) {
        while (i < j && a[j] >= pivot) j--;
        a[i] = a[j];
        while (i < j && a[i] <= pivot) i++;
        a[j] = a[i];
    }
    a[i] = pivot;
    return i;
}

void quickSortf(vector<int>& a) {
    partition(a, 0, a.size() - 1);
}

void bubblef(vector<int>& a) {
    for (int i = a.size() - 1; i > 0; i--) {
        if (a[i] < a[i - 1]) {
            swap(a[i], a[i - 1]);
        }
    }
}

void printArray(const vector<int>& a) {
    for (size_t i = 0; i < a.size(); i++) {
        cout << a[i];
        if (i != a.size() - 1) cout << " ";
    }
    cout << endl;
}

int main() {
    int n;
    cin >> n;

    vector<int> heapArr(n), quickArr(n), bubbleArr(n);

    for (int i = 0; i < n; i++) {
        cin >> heapArr[i];
    }

    quickArr = heapArr;
    bubbleArr = heapArr;

    buildheap(heapArr);
    printArray(heapArr);

    quickSortf(quickArr);
    printArray(quickArr);

    bubbleArr = quickArr;  
    bubblef(bubbleArr);
    printArray(bubbleArr);

    return 0;
}