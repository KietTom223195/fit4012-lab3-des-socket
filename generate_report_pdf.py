from pathlib import Path

from reportlab.lib import colors
from reportlab.lib.pagesizes import A4
from reportlab.lib.styles import ParagraphStyle, getSampleStyleSheet
from reportlab.lib.units import mm
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.platypus import Paragraph, SimpleDocTemplate, Spacer, Table, TableStyle


ROOT = Path(__file__).resolve().parent
OUTPUT = ROOT / "report-1page.pdf"
FONT_PATH = Path(r"C:\Windows\Fonts\arial.ttf")


def build_pdf() -> None:
    pdfmetrics.registerFont(TTFont("ArialUnicode", str(FONT_PATH)))

    styles = getSampleStyleSheet()
    title = ParagraphStyle(
        "TitleVN",
        parent=styles["Title"],
        fontName="ArialUnicode",
        fontSize=20,
        leading=24,
        textColor=colors.HexColor("#1f2933"),
        spaceAfter=8,
    )
    heading = ParagraphStyle(
        "HeadingVN",
        parent=styles["Heading2"],
        fontName="ArialUnicode",
        fontSize=11.5,
        leading=14,
        textColor=colors.HexColor("#b44d12"),
        spaceAfter=4,
        spaceBefore=4,
    )
    body = ParagraphStyle(
        "BodyVN",
        parent=styles["BodyText"],
        fontName="ArialUnicode",
        fontSize=10,
        leading=13,
        textColor=colors.HexColor("#1f2933"),
        spaceAfter=4,
    )
    small = ParagraphStyle(
        "SmallVN",
        parent=body,
        fontSize=9,
        leading=11,
        textColor=colors.HexColor("#52606d"),
    )

    doc = SimpleDocTemplate(
        str(OUTPUT),
        pagesize=A4,
        leftMargin=14 * mm,
        rightMargin=14 * mm,
        topMargin=12 * mm,
        bottomMargin=12 * mm,
    )

    story = [
        Paragraph("FIT4012 LAB 3", ParagraphStyle("Topline", parent=body, fontName="ArialUnicode", fontSize=9, textColor=colors.HexColor("#b44d12"))),
        Spacer(1, 3),
        Paragraph("Báo cáo 1 trang - Hệ thống gửi và nhận dữ liệu mã hóa DES qua Socket", title),
        Paragraph(
            "Bài lab xây dựng mô hình Sender/Receiver qua TCP socket, trong đó Sender tạo DES key 8 byte, IV 8 byte, "
            "mã hóa plaintext bằng DES-CBC kết hợp PKCS#7 và gửi packet theo thứ tự "
            "<font name='Courier'>key + iv + length + ciphertext</font>. Receiver nhận đúng cấu trúc này, "
            "tách header, đọc đủ số byte cần thiết và giải mã lại bản rõ.",
            body,
        ),
        Spacer(1, 4),
    ]

    meta = Table(
        [
            [
                Paragraph("<b>Thông tin nhóm</b><br/>Thành viên 1: Phạm Tuấn Kiệt - MSSV: 1874010152<br/>Thành viên 2: Triệu Vũ Nhật Anh - MSSV: 1871020052", body),
                Paragraph("<b>Phạm vi và ethics</b><br/>Chỉ demo trên localhost hoặc mạng nội bộ học tập; không dùng dữ liệu thật; không xem đây là giao thức an toàn để triển khai ngoài đời thực.", body),
            ]
        ],
        colWidths=[88 * mm, 88 * mm],
    )
    meta.setStyle(
        TableStyle(
            [
                ("BACKGROUND", (0, 0), (-1, -1), colors.HexColor("#fffdf8")),
                ("BOX", (0, 0), (-1, -1), 0.5, colors.HexColor("#d9e2ec")),
                ("INNERGRID", (0, 0), (-1, -1), 0.5, colors.HexColor("#d9e2ec")),
                ("VALIGN", (0, 0), (-1, -1), "TOP"),
                ("LEFTPADDING", (0, 0), (-1, -1), 8),
                ("RIGHTPADDING", (0, 0), (-1, -1), 8),
                ("TOPPADDING", (0, 0), (-1, -1), 6),
                ("BOTTOMPADDING", (0, 0), (-1, -1), 6),
            ]
        )
    )
    story.extend([meta, Spacer(1, 6)])

    sections = [
        (
            "1. Quy trình hoạt động",
            "Receiver mở cổng bằng bind(), listen(), accept(). Sender chủ động connect(), mã hóa dữ liệu bằng DES-CBC, pad theo PKCS#7, rồi gửi key, IV, header 4 byte chứa độ dài và cuối cùng là ciphertext. Receiver dùng parse_header() và recv_exact() để đọc chính xác từng thành phần trước khi gọi decrypt_des_cbc().",
        ),
        (
            "2. Cài đặt",
            "des_socket_utils.py chứa pad/unpad, encrypt/decrypt, build/parse packet. sender.py phụ trách gửi, receiver.py phụ trách nhận và giải mã. Ngoài ra app.py cung cấp dashboard web để bật receiver, gửi bản tin, xem key/IV/ciphertext và giải mã thủ công trực quan hơn.",
        ),
        (
            "3. Kiểm thử và minh chứng",
            "Bộ test hiện có xác nhận happy path, packet contract, pad/unpad, tamper ciphertext, wrong key và web UI. Tổng kết verify hiện tại là 10 passed. Minh chứng chạy thật được lưu tại logs/sender-demo.log, logs/receiver-demo.log và logs/receiver-stdout.log.",
        ),
        (
            "4. Rủi ro và hướng cải tiến",
            "Điểm yếu lớn nhất là key và IV được gửi plaintext trên cùng kênh TCP, nên người nghe lén có thể giải mã ciphertext. Giao thức hiện tại cũng chưa có xác thực toàn vẹn và chưa có cơ chế trao đổi khóa an toàn. Nếu triển khai thật, cần thay DES bằng AES-GCM hoặc đặt kênh TLS, kèm xác thực thông điệp và kiểm soát protocol chặt chẽ hơn.",
        ),
    ]

    for name, text in sections:
        story.append(Paragraph(name, heading))
        story.append(Paragraph(text, body))

    story.extend(
        [
            Spacer(1, 4),
            Paragraph(
                "Nguồn đề bài: ThS. Lê Thị Thùy Trang, 2026-04-20. Báo cáo này tóm tắt phần cài đặt, kiểm thử và nhận xét bảo mật cho phạm vi học tập của Lab 3.",
                small,
            ),
        ]
    )

    doc.build(story)


if __name__ == "__main__":
    build_pdf()
