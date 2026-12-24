"use client";
import { API, usePoll, Offline } from "../shared";

export default function Orders() {
  const { data, online, refresh } = usePoll("/orders");

  const { data: trades } = usePoll("/trades");

  const matches = (o) =>
    (trades || [])
      .filter((t) => (o.side === "buy" ? t.buyId : t.sellId) === o.id)
      .reverse()
      .map((t) => (
        <div key={t.id}>
          {t.quantity} {o.side === "buy" ? "from sell" : "to buy"} order {o.side === "buy" ? `S${t.sellId}` : `B${t.buyId}`} at {t.price}
        </div>
      ));

  async function cancel(id) {
    try {
      await fetch(`${API}/orders/${id}`, { method: "DELETE" });
    } catch {}
    refresh();
  }

  return (
    <>
      <h1>Orders</h1>
      <Offline online={online} />
      <div className="panel">
        <table>
          <thead>
            <tr><th>Order ID</th><th>Side</th><th>Price</th><th>Filled</th><th>Status</th><th>Matched with</th><th></th></tr>
          </thead>
          <tbody>
            {(data || []).map((o) => (
              <tr key={o.id}>
                <td>{o.side === "buy" ? "B" : "S"}{o.id}</td>
                <td className={o.side === "buy" ? "green" : "red"}>{o.side}</td>
                <td>{o.price}</td>
                <td>{o.filled} of {o.quantity}</td>
                <td>{o.status}</td>
                <td>{matches(o)}</td>
                <td>
                  {(o.status === "Open" || o.status === "Partly filled") && (
                    <button onClick={() => cancel(o.id)}>Cancel</button>
                  )}
                </td>
              </tr>
            ))}
          </tbody>
        </table>
        {data?.length === 0 && <p>No orders yet. Place one on the Trade page.</p>}
      </div>
    </>
  );
}
