
import React, { useState, useEffect } from 'react';
import { ValentineCard } from './components/ValentineCard';
import { Celebration } from './components/Celebration';
import { FloatingHearts } from './components/FloatingHearts';

const App: React.FC = () => {
  const [isAccepted, setIsAccepted] = useState(false);

  const handleAccept = () => {
    setIsAccepted(true);
  };

  return (
    <div className="min-h-screen flex items-center justify-center p-4 relative overflow-hidden bg-pink-50">
      <FloatingHearts count={20} />
      
      {!isAccepted ? (
        <ValentineCard onAccept={handleAccept} name="Gargi" />
      ) : (
        <Celebration name="Gargi" />
      )}
    </div>
  );
};

export default App;
