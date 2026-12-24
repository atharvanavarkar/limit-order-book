import Link from "next/link";
import "./globals.css";

export const metadata = { title: "Limit order book" };

export default function Layout({ children }) {
  return (
    <html lang="en">
      <body>
        <header>
          <b>Limit order book</b>
          <nav>
            <Link href="/">Trade</Link>
            <Link href="/orders">Orders</Link>
            <Link href="/trades">Trade history</Link>
          </nav>
        </header>
        <main>{children}</main>
      </body>
    </html>
  );
}
