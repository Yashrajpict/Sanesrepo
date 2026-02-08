
import React, { useEffect, useState } from 'react';

interface CelebrationProps {
  name: string;
}

export const Celebration: React.FC<CelebrationProps> = ({ name }) => {
  const [showContent, setShowContent] = useState(false);

  useEffect(() => {
    setTimeout(() => setShowContent(true), 300);
  }, []);

  return (
    <div className={`transition-opacity duration-1000 ${showContent ? 'opacity-100' : 'opacity-0'} text-center z-10 max-w-lg`}>
      <div className="bg-white p-8 md:p-12 rounded-3xl shadow-2xl border-4 border-pink-200">
        <h1 className="text-4xl md:text-5xl font-bold text-rose-600 mb-2 animate-pulse uppercase tracking-tight">
          It's a date then! ❤️
        </h1>
        <p className="text-xl text-gray-600 mb-8 uppercase font-bold tracking-wide">
          Knew you'd say yes, {name}
        </p>
        
        <div className="rounded-2xl overflow-hidden shadow-inner mb-8 bg-pink-50 p-2 border border-pink-100">
          <img 
            src="https://media.giphy.com/media/v1.Y2lkPTc5MGI3NjExMGg5MW91MGNmbnE0endxZ2VicHYzNDJ4d2dkbnFmdHFyNmd1ZWpuMiZlcD12MV9naWZzX3NlYXJjaCZjdD1n/l0MYt5jPR6QX5pnqM/giphy.gif" 
            alt="Celebrating Happy Dance"
            className="w-full h-auto rounded-xl"
          />
        </div>

        <div className="space-y-4">
          <h2 className="text-2xl font-black text-gray-800 uppercase tracking-tighter">
            Thank you for being my valentine 🎀
          </h2>
          {/* Emojis removed as requested */}
        </div>
      </div>

      <button 
        onClick={() => window.location.reload()}
        className="mt-8 text-rose-400 hover:text-rose-600 font-bold uppercase tracking-widest text-sm underline transition-colors"
      >
        I want to see the owl again!
      </button>
    </div>
  );
};
