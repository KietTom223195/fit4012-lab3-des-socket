# Report 1 Page - Lab 3 DES qua Socket

## Thông tin nhóm
- Thành viên 1: Phạm Tuấn Kiệt - MSSV: 1874010152
- Thành viên 2: Triệu Vũ Nhật Anh - MSSV: 1871020052

## Mục tiêu và phạm vi
Lab xây dựng hệ thống Sender/Receiver truyền bản tin qua TCP socket và mã hóa bằng DES-CBC. Mục tiêu là hiểu rõ vai trò của DES key 8 byte, IV 8 byte, padding PKCS#7, header 4 byte chứa độ dài ciphertext, và quy trình `connect -> sendall -> recv_exact -> decrypt`. Bài làm được thực hiện trong môi trường học tập nội bộ, không xem đây là một giao thức an toàn để đưa vào hệ thống thực tế.

## Quy trình hoạt động
Receiver đóng vai trò mở cổng và chờ kết nối bằng `bind()`, `listen()` và `accept()`. Sender chủ động tạo kết nối bằng `connect()`, sau đó tạo DES key và IV, mã hóa plaintext bằng DES-CBC, pad dữ liệu theo PKCS#7, và gửi packet theo thứ tự `key + iv + length header + ciphertext`. Receiver đọc đúng 20 byte header đầu tiên, tách key, IV và độ dài bằng `parse_header()`, sau đó dùng `recv_exact()` để nhận đủ số byte ciphertext trước khi giải mã. PKCS#7 giúp plaintext có độ dài là bội số của 8 byte, đồng thời cho phép phát hiện một số trường hợp dữ liệu bị sửa đổi thông qua kiểm tra padding.

## Cài đặt và kiểm thử
Phần mã hóa/giải mã nằm trong `des_socket_utils.py`; `sender.py` phụ trách gửi, `receiver.py` phụ trách nhận và giải mã; `app.py` bổ sung dashboard web để demo thân thiện hơn. Bộ kiểm thử hiện có đã xác nhận happy path, contract packet, pad/unpad, tamper ciphertext, wrong key, và các chức năng web cơ bản. Bên cạnh đó, hệ thống đã có các cơ chế quan trọng cho lỗi giao thức như `recv_exact()` để tránh đọc thiếu dữ liệu, check độ dài header, check bội số block và check padding. Log chạy thật được lưu tại `logs/sender-demo.log`, `logs/receiver-demo.log` và `logs/receiver-stdout.log`; kết quả verify hiện tại đạt `10 passed`.

## Kết quả, rủi ro và hướng cải tiến
Hệ thống gửi nhận thành công trên localhost và có thể demo qua web UI hoặc qua hai terminal riêng. Receiver giải mã đúng plaintext nếu packet hợp lệ, và sẽ báo lỗi khi dữ liệu có dấu hiệu hỏng về độ dài hoặc padding. Rủi ro bảo mật lớn nhất là key và IV được gửi plaintext trên cùng kênh TCP, vì vậy bất kỳ ai nghe lén đường truyền đều có thể giải mã ciphertext. Nếu đưa vào thực tế, cần thay DES bằng AES-GCM hoặc TLS, bổ sung cơ chế xác thực toàn vẹn thông điệp, và thay truyền khóa trực tiếp bằng một cơ chế trao đổi khóa an toàn hơn.
