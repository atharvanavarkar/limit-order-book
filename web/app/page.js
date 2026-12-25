"use client";
import { useState } from "react";
import { API, usePoll, Offline } from "./shared";

export default function Trade() {
  const { data, online, refresh } = usePoll("/book");
  const book = data || { bids: [], asks: [] };
  const [form, setForm] = useState({ price: "101", quantity: "5" });
  const [message, setMessage] = useState("Place an order to start.");

  async function place(side) {
    try {
      const res = await fetch(`${API}/orders`, {
        method: "POST",
        body: JSON.stringify({ side, price: Number(form.price), quantity: Number(form.quantity) }),
      });
      const result = await res.json();
      if (!res.ok) return setMessage(result.error);
      const fills = result.fills.map((f) => `${f.quantity} at ${f.price}`).join(", ");
      setMessage(fills ? `Order ${side === "buy" ? "B" : "S"}${result.id} filled ${fills}` : `Order ${side === "buy" ? "B" : "S"}${result.id} is waiting in the book`);
      refresh();
    } catch {
      setMessage("Could not reach the server.");
    }
  }

  const trades = usePoll("/trades").data || []; // newest first
  const last = trades[0];
  const spreadValue = book.asks[0] && book.bids[0] ? (book.asks[0].price - book.bids[0].price).toFixed(2) : "–";
  const stats = [
    ["Last price", last ? last.price : "–"],
    ["Spread", spreadValue],
    ["Trades", trades.length],
    ["Engine p99 add (benchmark)", "700 ns"],
  ];

  const prices = trades.slice(0, 100).map((t) => t.price).reverse();
  const low = Math.min(...prices);
  const range = Math.max(...prices) - low || 1;
  const points = prices
    .map((p, i) => `${(i / (prices.length - 1)) * 500},${110 - ((p - low) / range) * 100}`)
    .join(" ");

  const biggest = Math.max(1, ...[...book.bids, ...book.asks].map((l) => l.quantity));
  const rows = (levels, color) =>
    levels.map((l) => (
      <div key={l.price} className="row"
        style={{ background: `linear-gradient(to left, ${color} ${(l.quantity / biggest) * 100}%, transparent 0)` }}>
        <span>{l.price}</span>
        <span>{l.quantity}</span>
      </div>
    ));

  const field = (name, label, type) => (
    <label>
      {label}
      <input style={{ display: "block", width: "100%" }} type={type} value={form[name]}
        onChange={(e) => setForm({ ...form, [name]: e.target.value })} />
    </label>
  );

  return (
    <>
      <Offline online={online} />
      <div className="stats">
        {stats.map(([label, value]) => (
          <div key={label} className="panel">
            <small>{label}</small>
            <strong>{value}</strong>
          </div>
        ))}
      </div>
      <section className="panel chart">
        <h2>Trade price (last 100 trades)</h2>
        {prices.length > 1 ? (
          <>
            <small>High {low + (Math.max(...prices) - low)} · Low {low}</small>
            <svg viewBox="0 0 500 120" preserveAspectRatio="none" role="img" aria-label="Recent trade prices">
              <polyline points={points} fill="none" stroke="#122230" strokeWidth="2" vectorEffect="non-scaling-stroke" />
            </svg>
          </>
        ) : (
          <p>The chart appears after two trades.</p>
        )}
      </section>
      <div className="cols">
        <section className="panel book">
          <div className="row"><b>Price</b><b>Quantity</b></div>
          {rows([...book.asks].reverse(), "#f6d5d1")}
          <div className="spread">
            {book.asks[0] && book.bids[0] ? `Spread ${(book.asks[0].price - book.bids[0].price).toFixed(2)}` : "No spread yet"}
          </div>
          {rows(book.bids, "#cdebdf")}
        </section>
        <section className="panel form">
          {field("price", "Price", "number")}
          {field("quantity", "Quantity", "number")}
          <div className="pair">
            <button className="buy" onClick={() => place("buy")}>Buy</button>
            <button className="sell" onClick={() => place("sell")}>Sell</button>
          </div>
          <p role="status">{message}</p>
        </section>
      </div>
      <section className="panel recent">
        <h2>Recent trades</h2>
        <table>
          <thead>
            <tr><th>Time</th><th>Buy order ID</th><th>Sell order ID</th><th>Price</th><th>Quantity</th></tr>
          </thead>
          <tbody>
            {trades.slice(0, 5).map((t) => (
              <tr key={t.id}>
                <td>{new Date(t.time).toLocaleTimeString()}</td>
                <td className="green">B{t.buyId}</td>
                <td className="red">S{t.sellId}</td>
                <td>{t.price}</td>
                <td>{t.quantity}</td>
              </tr>
            ))}
          </tbody>
        </table>
      </section>
    </>
  );
}