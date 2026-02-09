// DigitalThermometer.ino: now, lowest and highest. -127 means the sensor is missing.
export default {
  speed: 1,
  note: 'The probe needs a moment to follow, as a real one does.',
  controls: [
    { type: 'range', id: 'warmth', label: 'Temperature at the probe', min: -20, max: 80, step: 0.5, value: 24, unit: '°C' },
    { type: 'switch', id: 'probe', label: 'Probe connected', value: true },
  ],
  create: (c) => ({ probe: c.warmth, lowest: NaN, highest: NaN, top: 'Measuring', bottom: '', next: 1000 }),
  step(s, c, dt, now) {
    s.probe += (c.warmth - s.probe) * Math.min(1, dt / 3);
    if (now < s.next) return;
    s.next = now + 1000;
    if (!c.probe) { s.top = 'No sensor'; s.bottom = 'Check pin 2'; return; }
    const celsius = Math.round(s.probe * 16) / 16; // the sensor reports sixteenths
    if (!(s.lowest <= celsius)) s.lowest = celsius;
    if (!(s.highest >= celsius)) s.highest = celsius;
    s.top = `Now ${celsius.toFixed(1)}°C`;
    s.bottom = `${s.lowest.toFixed(1)} to ${s.highest.toFixed(1)}`;
  },
  mount(stage, { lcd }, s) {
    const show = lcd(stage);
    return () => show(s.top, s.bottom);
  },
};
