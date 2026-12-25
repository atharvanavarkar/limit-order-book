"use client";
import { useCallback, useEffect, useState } from "react";

export const API = process.env.NEXT_PUBLIC_API_URL || "http://localhost:8080";

export function usePoll(path) {
  const [data, setData] = useState(null);
  const [online, setOnline] = useState(true);
  const refresh = useCallback(async () => {
    try {
      const res = await fetch(API + path, { cache: "no-store" });
      setData(await res.json());
      setOnline(true);
    } catch {
      setOnline(false);
    }
  }, [path]);
  useEffect(() => {
    refresh();
    const timer = setInterval(refresh, 1000);
    return () => clearInterval(timer);
  }, [refresh]);
  return { data, online, refresh };
}

export const Offline = ({ online }) =>
  online ? null : <p role="alert">Server offline. Run server.exe and this page will reconnect.</p>;
