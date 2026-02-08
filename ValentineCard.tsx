
import React, { useState, useCallback, useRef } from 'react';

interface ValentineCardProps {
  onAccept: () => void;
  name: string;
}

export const ValentineCard: React.FC<ValentineCardProps> = ({ onAccept, name }) => {
  const [noButtonPos, setNoButtonPos] = useState({ x: 0, y: 0 });
  const [hoverCount, setHoverCount] = useState(0);
  const containerRef = useRef<HTMLDivElement>(null);

  const moveButton = useCallback(() => {
    if (!containerRef.current) return;
    
    const container = containerRef.current.getBoundingClientRect();
    const padding = 20;
    const btnWidth = 80;
    const btnHeight = 40;

    const maxX = container.width / 2 - btnWidth - padding;
    const maxY = container.height / 2 - btnHeight - padding;
    const minX = -container.width / 2 + padding;
    const minY = -container.height / 2 + padding;

    // Generate random position within the container bounds
    const newX = Math.random() * (maxX - minX) + minX;
    const newY = Math.random() * (maxY - minY) + minY;

    setNoButtonPos({ x: newX, y: newY });
    setHoverCount(prev => prev + 1);
  }, []);

  const messages = [
    "Just say Yes already! 😉",
    "Knew you'd try to click no...",
    "Nice try! 😋",
    "You can't escape my love!",
    "Are you sure? 🥺",
    "Think again! 💖"
  ];

  return (
    <div 
      ref={containerRef}
      className="bg-white p-8 md:p-12 rounded-3xl shadow-2xl text-center max-w-md w-full relative z-10 border-4 border-pink-200 transform transition-all duration-500 hover:scale-105"
    >
      <div className="mb-6 flex justify-center">
        <div className="w-24 h-24 bg-pink-100 rounded-full flex items-center justify-center animate-bounce">
          <span className="text-5xl" role="img" aria-label="owl">🦉</span>
        </div>
      </div>
      
      <h1 className="text-3xl md:text-4xl font-bold text-gray-800 mb-2 uppercase tracking-tight">
        {name}, will you be my Valentine?
      </h1>
      
      <p className="text-pink-500 font-bold mb-10 h-6 text-lg tracking-wide">
        {hoverCount > 0 ? messages[hoverCount % messages.length] : "Waiting for your answer... ❤️"}
      </p>

      <div className="flex flex-col sm:flex-row items-center justify-center gap-6 mt-8">
        <button
          onClick={onAccept}
          className="bg-rose-500 hover:bg-rose-600 text-white font-black py-3 px-12 rounded-full text-xl shadow-lg hover:shadow-xl transform transition-all active:scale-95 z-20 min-w-[140px] uppercase"
        >
          Yes 💖
        </button>

        <button
          onMouseEnter={moveButton}
          onClick={moveButton}
          style={{
            transform: `translate(${noButtonPos.x}px, ${noButtonPos.y}px)`,
          }}
          className="bg-gray-100 hover:bg-gray-200 text-gray-500 font-bold py-2 px-6 rounded-full text-lg border border-gray-200 transition-transform duration-200 absolute sm:static uppercase"
        >
          No 😢
        </button>
      </div>
    </div>
  );
};
