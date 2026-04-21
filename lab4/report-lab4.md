# Báo cáo Lab 4 - Thực hành thuật toán DES và TripleDES

## 1. Mục tiêu bài thực hành

Bài Lab 4 yêu cầu xây dựng chương trình C++ mô phỏng thuật toán mã hóa khối DES và mở rộng sang TripleDES. Sau khi hoàn thành, chương trình cần thể hiện được quy trình sinh khóa vòng, mã hóa qua 16 vòng Feistel, giải mã bằng khóa vòng đảo ngược, xử lý nhiều block dữ liệu 64 bit và thực hiện TripleDES theo mô hình E-D-E.

Các yêu cầu chính của bài gồm:

- Phân tích quy trình hoạt động của DES.
- Cho phép người dùng nhập plaintext và key từ bàn phím.
- Nếu plaintext dài hơn 64 bit thì chia thành nhiều block 64 bit.
- Nếu block cuối chưa đủ 64 bit thì padding bằng bit `0`.
- Viết thêm chức năng giải mã DES.
- Viết chương trình mã hóa và giải mã TripleDES.

## 2. Tóm tắt thuật toán DES

DES là thuật toán mã hóa khóa đối xứng làm việc trên từng block dữ liệu 64 bit. Key đầu vào có độ dài 64 bit, nhưng thực tế chỉ 56 bit được dùng cho mã hóa, các bit còn lại đóng vai trò kiểm tra chẵn lẻ.

Quy trình DES trong chương trình gồm các bước:

1. Nhận plaintext dạng chuỗi bit và key 64 bit.
2. Padding plaintext bằng bit `0` nếu độ dài không phải bội số của 64.
3. Chia plaintext thành các block 64 bit.
4. Sinh 16 round keys từ key chính bằng PC-1, dịch trái từng nửa khóa, sau đó áp dụng PC-2.
5. Với mỗi block, áp dụng hoán vị khởi tạo IP.
6. Chia block thành `left` và `right`, mỗi phần 32 bit.
7. Thực hiện 16 vòng Feistel: mở rộng `right` từ 32 bit lên 48 bit, XOR với round key, thay thế qua S-box, hoán vị P-box, XOR với `left`, rồi hoán đổi hai nửa.
8. Sau vòng 16, ghép `right + left` và áp dụng hoán vị ngược `IP^-1` để tạo ciphertext.

Giải mã DES dùng cùng cấu trúc Feistel, nhưng thứ tự 16 round keys được đảo ngược.

## 3. Mô tả chương trình đã xây dựng

File chương trình: `lab4_des_triple_des.cpp`

Chương trình gồm các thành phần chính:

- Các hàm trợ giúp: chuyển đổi decimal/binary, XOR hai chuỗi bit, kiểm tra chuỗi bit hợp lệ, padding và chia block 64 bit.
- `KeyGenerator`: sinh 16 khóa vòng từ key 64 bit bằng bảng PC-1, PC-2 và lịch dịch trái.
- `DES`: thực hiện mã hóa và giải mã một block 64 bit bằng 16 vòng Feistel.
- Hàm mã hóa/giải mã DES nhiều block.
- Hàm mã hóa/giải mã TripleDES theo công thức E-D-E.
- Menu cho phép người dùng chọn phân tích DES, chạy ví dụ có sẵn, mã hóa/giải mã DES hoặc TripleDES.

## 4. Xử lý plaintext dài hơn 64 bit

Chương trình không giới hạn plaintext đúng 64 bit. Người dùng có thể nhập chuỗi bit dài bất kỳ. Nếu độ dài plaintext không chia hết cho 64, chương trình tự động thêm các bit `0` vào cuối cho đến khi đủ block 64 bit.

Ví dụ plaintext dài 68 bit sẽ được padding thành 128 bit, tương ứng 2 block. Mỗi block được mã hóa tuần tự bằng cùng key DES.

## 5. Giải mã DES

DES có cấu trúc Feistel nên quá trình giải mã không cần viết thuật toán hoàn toàn mới. Chương trình sử dụng lại hàm xử lý block, nhưng đảo ngược thứ tự round keys:

- Mã hóa dùng: `K1, K2, ..., K16`
- Giải mã dùng: `K16, K15, ..., K1`

Kết quả kiểm thử cho thấy ciphertext sau khi giải mã trả về đúng plaintext đã padding.

## 6. TripleDES

TripleDES trong chương trình dùng ba khóa `K1`, `K2`, `K3` và thực hiện theo mô hình E-D-E:

```text
Ciphertext = E_K3(D_K2(E_K1(Plaintext)))
```

Quá trình giải mã đảo ngược lại:

```text
Plaintext = D_K1(E_K2(D_K3(Ciphertext)))
```

Cách này giúp tăng độ an toàn so với DES đơn vì dữ liệu phải đi qua ba lượt DES với ba khóa khác nhau.

## 7. Kết quả chạy thử

### 7.1 Ví dụ DES có sẵn trong đề

Plaintext:

```text
0001001000110100010101100111100010011010101111001101111011110001
```

Key:

```text
0001001100110100010101110111100110011011101111001101111111110001
```

Kết quả chương trình:

```text
Ciphertext: 0111111010111111010001001001001100100011111110101111101011111000
Decrypt:    0001001000110100010101100111100010011010101111001101111011110001
```

### 7.2 Kiểm thử plaintext dài hơn 64 bit

Plaintext được padding thành 2 block 64 bit. Sau khi mã hóa và giải mã, chương trình trả lại đúng plaintext sau padding.

```text
Plaintext sau padding: 00010010001101000101011001111000100110101011110011011110111100011111000000000000000000000000000000000000000000000000000000000000
Decrypt DES:           00010010001101000101011001111000100110101011110011011110111100011111000000000000000000000000000000000000000000000000000000000000
```

### 7.3 Kiểm thử TripleDES

Kết quả TripleDES cho thấy ciphertext được giải mã ngược lại đúng plaintext ban đầu.

```text
Ciphertext TripleDES:  0000001110111100011110101000010110111001101100110101010010100110
Decrypt TripleDES:     0001001000110100010101100111100010011010101111001101111011110001
```

## 8. Cách biên dịch và chạy

Biên dịch bằng MSVC trên Windows:

```powershell
cl /std:c++17 /EHsc /Fe:lab4_des_triple_des.exe lab4_des_triple_des.cpp
```

Chạy chương trình:

```powershell
.\lab4_des_triple_des.exe
```

Chương trình hiển thị menu:

```text
1. Phan tich quy trinh DES (Q1)
2. Chay vi du DES co san trong de
3. Ma hoa va giai ma DES nhap tu ban phim (Q2, Q3)
4. Ma hoa va giai ma TripleDES E-D-E (Q4)
0. Thoat
```

## 9. Nhận xét

Chương trình đã đáp ứng các yêu cầu chính của Lab 4: mô phỏng đầy đủ DES, sinh khóa vòng, mã hóa và giải mã theo cấu trúc Feistel, xử lý plaintext nhiều block và triển khai TripleDES. DES hiện nay không còn an toàn để dùng trong thực tế do kích thước khóa nhỏ, nhưng việc cài đặt lại thuật toán giúp hiểu rõ cơ chế mã hóa khối, vai trò của hoán vị, S-box, round key và nguyên lý giải mã bằng khóa vòng đảo ngược.

## 10. Nguồn tham khảo

- Tài liệu Lab 4: `Lab 4 Thực hành thuật toán DES^J TripleDES.pdf`
- Nội dung lý thuyết và bảng hoán vị theo hướng dẫn của bài thực hành.
