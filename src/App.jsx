import { useState } from 'react';
import { practicals } from './practicals';
import './style.css';

export default function App() {
  const [copied, setCopied] = useState(null);

  async function copyCode(id) {
    try {
      const response = await fetch(`/codes/${id}.cpp`);
      if (!response.ok) throw new Error('Could not load code');
      const code = await response.text();
      await navigator.clipboard.writeText(code);
      setCopied(id);
      window.setTimeout(() => setCopied(null), 1600);
    } catch {
      setCopied(`error-${id}`);
      window.setTimeout(() => setCopied(null), 2000);
    }
  }

  return (
    <main className="page">
      <h1>DAA Practicals</h1>
      <div className="list">
        {practicals.map((practical) => (
          <div className="item" key={practical.id}>
            <span className="name">{practical.id}. {practical.name}</span>
            <button onClick={() => copyCode(practical.id)}>
              {copied === practical.id ? 'Copied!' : copied === `error-${practical.id}` ? 'Try again' : 'Copy'}
            </button>
          </div>
        ))}
      </div>
    </main>
  );
}
