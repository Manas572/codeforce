
import base64
import hashlib
import hmac
import json
import struct
import time
import urllib.request
import urllib.error

EMAIL = "manaskumar20056@gmail.com"
GIST = "https://gist.github.com/Manas572/b62fc17c4e82fe112931c6c648225d6b"
URL = "https://api.challenge.hennge.com/challenges/backend-recursion/004"


def totp(secret: bytes, digits=10, step=30) -> str:
    counter = int(time.time()) // step

    h = hmac.new(
        secret,
        struct.pack(">Q", counter),
        hashlib.sha512
    ).digest()

    offset = h[-1] & 0x0F
    code = struct.unpack(">I", h[offset:offset + 4])[0] & 0x7FFFFFFF

    return str(code % (10 ** digits)).zfill(digits)


def main():
    password = totp(
        (EMAIL + "HENNGECHALLENGE004").encode("ascii")
    )

    auth = base64.b64encode(
        f"{EMAIL}:{password}".encode("ascii")
    ).decode("ascii")

    body = json.dumps({
        "github_url": GIST,
        "contact_email": EMAIL,
        "solution_language": "python",
    }).encode("utf-8")

    req = urllib.request.Request(
        URL,
        data=body,
        method="POST",
        headers={
            "Content-Type": "application/json",
            "Authorization": f"Basic {auth}",
        },
    )

    try:
        with urllib.request.urlopen(req, timeout=15) as response:
            print("HTTP Status:", response.status)
            print("Response:", response.read().decode("utf-8"))

    except urllib.error.HTTPError as e:
        print("HTTP Error:", e.code)
        print("Response:", e.read().decode("utf-8"))

    except urllib.error.URLError as e:
        print("Network Error:", e.reason)


if __name__ == "__main__":
    main()
