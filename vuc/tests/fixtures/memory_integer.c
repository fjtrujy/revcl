void transfer(int data[], int i) {
    int value;
    value = data[0];
    data[1] = value;
    value = data[i];
    data[i] = value;
}
void main() {}
