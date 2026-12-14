void transfer(float4 data[], int i) {
    float value;
    value = data[0].x;
    data[1].y = value;
    value = data[i].z;
    data[i].w = -value;
}
void main() {}
