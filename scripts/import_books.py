import csv
import os
import requests

API_URL = "http://localhost/livraria-api/livros.php"

BASE_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DATA_DIR = os.path.join(BASE_DIR, "data")
CSV_FILE = os.path.join(DATA_DIR, "books_import.csv")


def fetch_books_from_api():
    response = requests.get(API_URL, timeout=10)
    response.raise_for_status()

    result = response.json()

    if result.get("status") != "success":
        raise Exception("API returned an error.")

    return result.get("data", [])


def save_books_to_csv(books):
    os.makedirs(DATA_DIR, exist_ok=True)

    with open(CSV_FILE, mode="w", newline="", encoding="utf-8") as file:
        writer = csv.writer(file, delimiter=";")

        writer.writerow(["titulo", "autor", "isbn", "data_adicao", "estoque"])

        for book in books:
            writer.writerow([
                book.get("titulo", ""),
                book.get("autor", ""),
                book.get("isbn", ""),
                book.get("data_adicao", ""),
                book.get("estoque", 0)
            ])

    print(f"{len(books)} books imported to {CSV_FILE}")


def main():
    books = fetch_books_from_api()
    save_books_to_csv(books)


if __name__ == "__main__":
    main()