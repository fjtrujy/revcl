void transfer(float4 data[], int i) {
    int value;
    value = int(data[i].x);
    data[i].y = float(value);
}
void main() {}
