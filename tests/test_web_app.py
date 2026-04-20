from app import create_app, state
from des_socket_utils import encrypt_des_cbc


def test_web_dashboard_homepage_loads():
    app = create_app()
    app.testing = True
    client = app.test_client()

    response = client.get("/")

    assert response.status_code == 200
    page = response.get_data(as_text=True)
    assert "DES Socket Dashboard" in page
    assert "Khởi động Receiver" in page


def test_web_dashboard_rejects_empty_message():
    app = create_app()
    app.testing = True
    client = app.test_client()

    response = client.post(
        "/sender/send",
        data={"host": "127.0.0.1", "port": "6000", "message": ""},
        follow_redirects=True,
    )

    assert response.status_code == 200
    assert "Bạn cần nhập bản tin trước khi gửi." in response.get_data(as_text=True)


def test_web_dashboard_can_mark_receiver_started():
    app = create_app()
    app.testing = True
    client = app.test_client()

    state.receiver_running = False

    response = client.post(
        "/receiver/start",
        data={"host": "127.0.0.1", "port": "6500", "timeout": "1"},
        follow_redirects=True,
    )

    assert response.status_code == 200
    assert "Đã khởi động receiver" in response.get_data(as_text=True)


def test_web_dashboard_can_decrypt_hex_payload():
    app = create_app()
    app.testing = True
    client = app.test_client()
    key, iv, ciphertext = encrypt_des_cbc(b"Xin chao FIT4012", key=b"12345678", iv=b"abcdefgh")

    response = client.post(
        "/decrypt",
        data={
            "key_hex": key.hex(),
            "iv_hex": iv.hex(),
            "ciphertext_hex": ciphertext.hex(),
        },
        follow_redirects=True,
    )

    assert response.status_code == 200
    page = response.get_data(as_text=True)
    assert "Giải mã thủ công thành công." in page
    assert "Xin chao FIT4012" in page
