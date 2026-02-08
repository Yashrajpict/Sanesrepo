
import React, { useMemo } from 'react';

interface FloatingHeartsProps {
  count: number;
}

export const FloatingHearts: React.FC<FloatingHeartsProps> = ({ count }) => {
  const hearts = useMemo(() => {
    return Array.from({ length: count }).map((_, i) => ({
      id: i,
      left: `${Math.random() * 100}%`,
      delay: `${Math.random() * 10}s`,
      duration: `${10 + Math.random() * 10}s`,
      size: `${20 + Math.random() * 40}px`,
      opacity: 0.1 + Math.random() * 0.4,
    }));
  }, [count]);

  return (
    <div className="fixed inset-0 pointer-events-none z-0">
      <style>
        {`
          @keyframes float {
            0% { transform: translateY(110vh) rotate(0deg); opacity: 0; }
            20% { opacity: 1; }
            80% { opacity: 1; }
            100% { transform: translateY(-10vh) rotate(360deg); opacity: 0; }
          }
        `}
      </style>
      {hearts.map((heart) => (
        <div
          key={heart.id}
          className="absolute"
          style={{
            left: heart.left,
            bottom: '-10vh',
            animation: `float ${heart.duration} linear infinite`,
            animationDelay: heart.delay,
            fontSize: heart.size,
            opacity: heart.opacity,
          }}
        >
          {['❤️', '💖', '💗', '💕', '💘'][Math.floor(Math.random() * 5)]}
        </div>
      ))}
    </div>
  );
};
