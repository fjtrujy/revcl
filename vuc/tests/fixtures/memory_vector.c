void transfer(float4 data[], int i) {
    float4 value;
    value = data[0];
    data[1] = value;
    value = data[i];
    data[i] = value;
}
void main() {}
