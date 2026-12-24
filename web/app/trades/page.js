"use client";
import { usePoll, Offline } from "../shared";

export default function Trades() {
  const { data, online } = usePoll("/trades");
  return (
    <>
      <h1>Trade history</h1>
      <Offline online={online} />
      <div className="panel">
        <table>
          <thead>
            <tr><th>Trade</th><th>Time</th><th>Buy order ID</th><th>Sell order ID</th><th>Price</th><th>Quantity</th></tr>
          </thead>
          <tbody>
            {(data || []).map((t) => (
              <tr key={t.id}>
                <td>{t.id}</td>
                <td>{new Date(t.time).toLocaleTimeString()}</td>
                <td className="green">B{t.buyId}</td>
                <td className="red">S{t.sellId}</td>
                <td>{t.price}</td>
                <td>{t.quantity}</td>
              </tr>
            ))}
          </tbody>
        </table>
        {data?.length === 0 && <p>No trades yet. A trade happens when a buy and a sell price cross.</p>}
      </div>
    </>
  );
}
