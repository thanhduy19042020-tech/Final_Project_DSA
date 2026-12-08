# REQUIREMENT 1 – PHÂN TÍCH HÌNH THỨC (FORMAL ANALYSIS)

## 1. Giới thiệu

Bài toán N-Queens là một bài toán tìm kiếm tổ hợp, trong đó cần đặt N quân hậu lên bàn cờ kích thước N × N sao cho không có hai quân hậu nào có thể tấn công lẫn nhau.

Điều kiện của bài toán:

- Mỗi hàng chỉ có một quân hậu.
- Mỗi cột chỉ có một quân hậu.
- Không có hai quân hậu nằm trên cùng một đường chéo.

Trong project này, hai phương pháp giải được triển khai để so sánh:

- **Plain Backtracking:** Thuật toán quay lui sử dụng các mảng Boolean để kiểm tra vị trí hợp lệ.
- **Bitmask Backtracking:** Thuật toán quay lui sử dụng các phép toán bitwise để quản lý cột và đường chéo.

Mục tiêu của phần phân tích này là xác định kích thước cây tìm kiếm, giải thích cơ chế cắt tỉa của Bitmask Solver và đánh giá tốc độ tăng trưởng số node thông qua dữ liệu benchmark thực nghiệm.

## 2. Phân tích kích thước cây tìm kiếm (Search-tree Size)

### 2.1. Cấu trúc cây tìm kiếm

Thuật toán sử dụng phương pháp Backtracking để đặt từng quân hậu theo thứ tự từ hàng đầu tiên đến hàng cuối cùng.

Cây tìm kiếm được tổ chức như sau:

- **Nút gốc (Root):** Bàn cờ chưa có quân hậu nào.
- **Nút ở độ sâu k:** Trạng thái sau khi đã đặt k quân hậu.
- **Nút lá:** Trạng thái đã đặt đủ N quân hậu hoặc không còn vị trí hợp lệ để tiếp tục.

Mỗi lần gọi đệ quy, thuật toán tìm các cột có thể đặt quân hậu tại hàng hiện tại. Những vị trí vi phạm điều kiện của bài toán sẽ không được tiếp tục khám phá.

### 2.2. Ước lượng kích thước cây tìm kiếm

Để xác định giới hạn trên của cây tìm kiếm, trước tiên xét trường hợp chỉ áp dụng điều kiện mỗi cột có tối đa một quân hậu, chưa xét các đường chéo.

Ở độ sâu k, số cách chọn và sắp xếp k cột khác nhau từ N cột là:

P(N, k) = N! / (N-k)!

Trong đó:

- N là kích thước bàn cờ.
- k là số quân hậu đã được đặt.
- P(N, k) là số trạng thái tối đa ở độ sâu k nếu chỉ xét điều kiện không trùng cột.

Tổng số node tối đa theo giới hạn này được biểu diễn:

T(N) ≤ Σ P(N, k), với k từ 0 đến N.

Hay:

T(N) ≤ Σ [N!/(N-k)!], với k từ 0 đến N.

Tổng này có thể được chặn trên bởi:

T(N) < e × N!

Do đó, giới hạn trên về kích thước cây tìm kiếm là:

**T(N) = O(N!)**

Đây là giới hạn trên khi chỉ xét điều kiện không trùng cột. Trên thực tế, các điều kiện về đường chéo tiếp tục loại bỏ nhiều trạng thái không hợp lệ, khiến số node được khám phá nhỏ hơn giới hạn này.

### 2.3. Độ phức tạp thời gian

Mỗi node của Bitmask Solver thực hiện các phép toán bitwise để xác định vị trí hợp lệ.

Với giả định N nằm trong phạm vi biểu diễn của kiểu số nguyên được sử dụng, các phép toán bitwise như OR, AND, NOT, SHIFT có chi phí O(1).

Do đó, tổng chi phí tìm kiếm tỷ lệ với số node được khám phá:

T(N) = O(S(N))

Trong đó S(N) là tổng số node được khám phá trong cây tìm kiếm.

Vì kích thước cây tìm kiếm có giới hạn trên O(N!), độ phức tạp thời gian trong trường hợp xấu nhất có thể được chặn trên bởi:

**T(N) = O(N!)**

Đây là giới hạn trên của thuật toán. Số node thực tế thường thấp hơn nhờ cơ chế cắt tỉa các vị trí vi phạm điều kiện cột và đường chéo.

## 3. Cơ chế cắt tỉa (Pruning Mechanism)

### 3.1. Biểu diễn trạng thái bằng Bitmask

Thay vì sử dụng các mảng Boolean riêng biệt như Plain Backtracking, Bitmask Solver sử dụng ba biến bitmask để quản lý trạng thái bàn cờ:

- `colmask`: Lưu các cột đã được sử dụng.
- `ld`: Lưu các vị trí đang bị tấn công theo một hướng đường chéo.
- `rd`: Lưu các vị trí đang bị tấn công theo hướng đường chéo còn lại.

Mỗi bit tương ứng với một cột trên bàn cờ.

Nếu bit có giá trị 1, vị trí tương ứng không thể đặt quân hậu. Nếu bit có giá trị 0, vị trí đó có thể được xem xét.

Hai biến `ld` và `rd` biểu diễn các vị trí bị tấn công trên hàng hiện tại sau khi cập nhật từ những quân hậu đã đặt ở các hàng trước đó.

### 3.2. Xác định các vị trí hợp lệ

Trong chương trình, các vị trí có thể đặt quân hậu được tính bằng biểu thức:

```cpp
int available = ~(colmask | ld | rd) & all_ones;
```

Trong đó:

```cpp
int all_ones = (1 << n) - 1;
```

Ý nghĩa của các phép toán:

1. `colmask | ld | rd`: Kết hợp tất cả các vị trí đã bị chiếm hoặc đang bị tấn công.
2. `~(...)`: Đảo các bit để xác định những vị trí không bị tấn công.
3. `& all_ones`: Giới hạn kết quả trong N bit tương ứng với bàn cờ.

Kết quả của biểu thức `available` là tập hợp các vị trí hợp lệ để đặt quân hậu tại hàng hiện tại.

### 3.3. Cơ chế cắt tỉa các nhánh không hợp lệ

Bitmask Solver thực hiện cắt tỉa ngay tại bước xác định vị trí đặt quân hậu.

Nếu một vị trí đã nằm trong `colmask`, `ld` hoặc `rd`, vị trí đó sẽ không xuất hiện trong `available` và không được đưa vào quá trình đệ quy.

Điều này giúp thuật toán loại bỏ các nhánh vi phạm một trong những điều kiện sau:

- Trùng cột với quân hậu đã đặt.
- Nằm trên đường chéo bị tấn công từ một hướng.
- Nằm trên đường chéo bị tấn công từ hướng còn lại.

Sau khi xác định được các vị trí hợp lệ, thuật toán sử dụng phép toán:

```cpp
int bit = available & -available;
```

Phép toán này lấy bit 1 thấp nhất trong `available`, tương ứng với một vị trí hợp lệ.

Sau đó, vị trí vừa xét được loại khỏi danh sách:

```cpp
available -= bit;
```

Nhờ vậy, mỗi vị trí hợp lệ chỉ được xét một lần.

### 3.4. Cập nhật trạng thái khi đệ quy

Khi đặt một quân hậu, chương trình cập nhật ba bitmask và gọi đệ quy:

```cpp
solveBitmask(
    row + 1,
    (ld | bit) << 1,
    (rd | bit) >> 1,
    colmask | bit,
    n,
    solutions,
    nodes
);
```

Ý nghĩa:

- `colmask | bit`: Đánh dấu cột vừa sử dụng.
- `(ld | bit) << 1`: Cập nhật các vị trí bị tấn công theo hướng đường chéo thứ nhất cho hàng tiếp theo.
- `(rd | bit) >> 1`: Cập nhật các vị trí bị tấn công theo hướng đường chéo thứ hai cho hàng tiếp theo.

Việc dịch bit giúp cập nhật trạng thái đường chéo mà không cần duyệt từng phần tử của mảng.

### 3.5. Điều kiện kết thúc

Chương trình kiểm tra:

```cpp
if (colmask == all_ones) {
    solutions++;
    return;
}
```

Khi tất cả N cột đã được sử dụng, thuật toán đã đặt đủ N quân hậu.

Vì mỗi lần đệ quy chỉ đặt một quân hậu ở hàng tiếp theo và chỉ lựa chọn vị trí hợp lệ, trạng thái này tương ứng với một lời giải hoàn chỉnh.

Như vậy, Bitmask Solver không tiếp tục khám phá các nhánh không thỏa mãn điều kiện của bài toán.

## 4. Thực nghiệm và Curve Fitting

### 4.1. Phương pháp Benchmark

Để đánh giá sự tăng trưởng thực tế của cây tìm kiếm, project sử dụng chương trình benchmark viết bằng C++.

Chương trình so sánh Plain Backtracking và Bitmask Backtracking trên các kích thước bàn cờ:

**N = 1 đến N = 14.**

Với mỗi kích thước N, chương trình ghi nhận các thông số:

- Số lượng lời giải (`solutions`).
- Số node đã khám phá bởi Plain Backtracking (`nodes_plain`).
- Số node đã khám phá bởi Bitmask Backtracking (`nodes_bitmask`).
- Thời gian thực thi của Plain Backtracking (`time_plain`).
- Thời gian thực thi của Bitmask Backtracking (`time_bitmask`).
- Tỷ lệ tăng tốc (`speedup`).

Dữ liệu được xuất ra file `benchmark_final.csv` để phục vụ phân tích bằng Python.

Số node được đếm bằng lệnh:

```cpp
nodes++;
```

ở đầu hàm đệ quy `solveBitmask()` và `solvePlain()`.

Do đó, số node bao gồm:

- Node gốc.
- Các trạng thái trung gian trong quá trình tìm kiếm.
- Các trạng thái hoàn thành lời giải.
- Các trạng thái không thể tiếp tục mở rộng.

Trong phần Curve Fitting, chương trình Python sử dụng cột `nodes_bitmask` để phân tích sự tăng trưởng số node của Bitmask Solver theo N.

**Bảng 1. Kết quả benchmark của hai thuật toán**

| N | Solutions | Nodes Plain | Nodes Bitmask |
|---:|---:|---:|---:|
| 1 | 1 | 2 | 2 |
| 2 | 0 | 3 | 3 |
| 3 | 0 | 6 | 6 |
| 4 | 2 | 17 | 17 |
| 5 | 10 | 54 | 54 |
| 6 | 4 | 153 | 153 |
| 7 | 40 | 552 | 552 |
| 8 | 92 | 2,057 | 2,057 |
| 9 | 352 | 8,394 | 8,394 |
| 10 | 724 | 35,539 | 35,539 |
| 11 | 2,680 | 166,926 | 166,926 |
| 12 | 14,200 | 856,189 | 856,189 |
| 13 | 73,712 | 4,674,890 | 4,674,890 |
| 14 | 365,596 | 27,358,553 | 27,358,553 |

Có thể nhận thấy số node của hai thuật toán bằng nhau trên tất cả các kích thước bàn cờ được thử nghiệm.

Nguyên nhân là cả hai thuật toán đều sử dụng cùng một chiến lược tìm kiếm và cùng điều kiện kiểm tra tính hợp lệ của vị trí đặt quân hậu. Vì vậy, chúng khám phá cùng một tập hợp trạng thái.

Sự khác biệt chủ yếu nằm ở cách biểu diễn và xử lý trạng thái: Plain Backtracking sử dụng mảng Boolean, trong khi Bitmask Backtracking sử dụng các phép toán bitwise.

Điều này cho phép đánh giá lợi ích về thời gian thực thi của Bitmask Solver mà không làm thay đổi cấu trúc cây tìm kiếm.

Dữ liệu benchmark đầy đủ, bao gồm thời gian thực thi và speedup, được lưu tại:

[Download benchmark_final.csv](../results/benchmark_final.csv)

### 4.2. Xây dựng mô hình Exponential Curve Fitting

Mục tiêu là tìm một mô hình toán học mô tả mối quan hệ giữa kích thước bàn cờ N và số node được khám phá.

Mô hình tăng trưởng được lựa chọn:

Nodes(N) = A × e^(bN)

Trong đó:

- A là hệ số ban đầu.
- b là hệ số tăng trưởng theo hàm mũ.
- N là kích thước bàn cờ.

Để thực hiện hồi quy tuyến tính, hai vế được lấy logarithm tự nhiên:

ln(Nodes(N)) = ln(A) + bN

Đặt:

y = ln(Nodes(N))

a = ln(A)

Ta thu được phương trình tuyến tính:

y = a + bN

Chương trình Python sử dụng thư viện NumPy để tìm hệ số hồi quy:

```python
log_nodes = np.log(nodes)

b, a = np.polyfit(N, log_nodes, 1)
```

Sau đó, hệ số A được tính lại:

```python
A = np.exp(a)
```

Cơ số tăng trưởng được xác định:

```python
growth_base = np.exp(b)
```

Như vậy, mô hình có thể được biểu diễn dưới hai dạng tương đương:

Nodes(N) = A × e^(bN)

Nodes(N) = A × GrowthBase^N

### 4.3. Kết quả Curve Fitting

Sau khi chạy chương trình `curve_fitting.py` trên dữ liệu benchmark, thu được kết quả:

| Thông số | Giá trị |
|---|---:|
| A | 0.13065428 |
| b | 1.290981 |
| Growth Base | 3.636351 |
| R-squared | 0.984185 |

Thay các hệ số vào mô hình, ta có:

**Nodes(N) = 0.13065428 × e^(1.290981N)**

Hoặc:

**Nodes(N) = 0.13065428 × 3.636351^N**

**Biểu đồ thực nghiệm:**

![Exponential Curve Fitting of the Bitmask Solver](../results/node_growth.png)

*Figure 1. Exponential Curve Fitting of the Bitmask Solver's Search-Tree Growth.*

Theo mô hình thực nghiệm, khi N tăng thêm một đơn vị, số node dự đoán tăng khoảng 3.64 lần.

### 4.4. Đánh giá độ phù hợp của mô hình (R-squared)

Để đánh giá mức độ phù hợp của mô hình hồi quy, chương trình sử dụng hệ số xác định R-squared.

Công thức:

R² = 1 - SSres / SStot

Trong đó:

- SSres là tổng bình phương sai số giữa giá trị thực tế và giá trị dự đoán.
- SStot là tổng bình phương sai lệch của dữ liệu thực tế so với giá trị trung bình.

Kết quả thực nghiệm:

**R-squared = 0.984185**

Giá trị này cho thấy mô hình tuyến tính trên dữ liệu logarithm giải thích được khoảng 98.42% mức biến thiên của log(node count).

Điều này cho thấy mô hình Exponential Curve Fitting có độ phù hợp cao với dữ liệu benchmark trong phạm vi N được thử nghiệm.

Tuy nhiên, R-squared cao không chứng minh mô hình sẽ chính xác với mọi kích thước bàn cờ. Đây là mô hình thực nghiệm được xây dựng từ dữ liệu đo được, không phải bằng chứng toán học về độ phức tạp tiệm cận của thuật toán.

## 5. Thảo luận kết quả

Từ phân tích lý thuyết và thực nghiệm, có thể rút ra một số nhận xét.

Thứ nhất, về mặt lý thuyết, kích thước cây tìm kiếm có giới hạn trên O(N!). Điều này xuất phát từ việc mỗi hàng chỉ có một quân hậu và mỗi cột chỉ được sử dụng tối đa một lần.

Thứ hai, Bitmask Solver sử dụng các phép toán bitwise để kiểm tra cột và đường chéo. Những vị trí không hợp lệ bị loại bỏ trước khi gọi đệ quy, giúp tránh việc khám phá các nhánh không thỏa mãn điều kiện của bài toán.

Thứ ba, kết quả benchmark cho thấy số node được khám phá của Plain Backtracking và Bitmask Backtracking bằng nhau. Điều này là do cả hai thuật toán sử dụng cùng chiến lược tìm kiếm và cùng điều kiện cắt tỉa.

Tuy nhiên, Bitmask Solver có lợi thế về thời gian thực thi nhờ sử dụng các phép toán bitwise để xử lý trạng thái thay vì phải truy cập và cập nhật các mảng Boolean.

Thứ tư, kết quả Curve Fitting cho thấy số node được khám phá tăng nhanh theo kích thước bàn cờ. Mô hình thực nghiệm có cơ số tăng trưởng khoảng 3.636351 và R-squared đạt 0.984185.

Điều này cho thấy mặc dù Bitmask Solver có cơ chế cắt tỉa hiệu quả và thao tác kiểm tra vị trí nhanh, bài toán vẫn có đặc điểm tìm kiếm tổ hợp với số trạng thái tăng nhanh khi N tăng.

Cần lưu ý rằng mô hình Exponential Fitting chỉ mô tả xu hướng dữ liệu trong phạm vi benchmark N = 1 đến 14. Không thể sử dụng riêng kết quả này để kết luận độ phức tạp tiệm cận chính xác của thuật toán.

## 6. Kết luận

Thông qua phân tích hình thức và thực nghiệm, Bitmask Solver được đánh giá trên hai khía cạnh: kích thước cây tìm kiếm và hiệu quả cắt tỉa.

Về lý thuyết, cây tìm kiếm có giới hạn trên O(N!). Về triển khai, thuật toán sử dụng ba bitmask để quản lý cột và đường chéo, đồng thời loại bỏ các vị trí không hợp lệ trước khi thực hiện đệ quy.

Kết quả Curve Fitting thu được mô hình:

**Nodes(N) = 0.13065428 × 3.636351^N**

với R-squared = 0.984185.

Kết quả này cung cấp bằng chứng thực nghiệm cho xu hướng tăng trưởng nhanh của số node được khám phá khi kích thước bàn cờ tăng lên.

Như vậy, Requirement 1 đã kết hợp được phân tích lý thuyết về cây tìm kiếm, giải thích cơ chế pruning và đánh giá thực nghiệm bằng mô hình hồi quy hàm mũ.