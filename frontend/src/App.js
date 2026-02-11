import { useState } from 'react';
import {
  Container, Paper, TextField, Button, Alert, List, ListItem,
  ListItemText, Typography, Box, CircularProgress
} from '@mui/material';
import PlayArrowRoundedIcon from '@mui/icons-material/PlayArrowRounded';

function App() {
  const [expr, setExpr] = useState('');
  const [result, setResult] = useState(null);
  const [error, setError] = useState(null);
  const [history, setHistory] = useState([]);
  const [loading, setLoading] = useState(false);

  const calculate = async () => {
    if (!expr.trim()) return;
    setLoading(true);
    setResult(null);
    setError(null);
    try {
      const res = await fetch(`/calc?expr=${encodeURIComponent(expr)}`);
      const data = await res.json();
      if (data.error) {
        setError(data.error);
      } else {
        setResult(data.result);
        setHistory((prev) => [{ expr, result: data.result }, ...prev]);
      }
    } catch (e) {
      setError('Failed to reach the server');
    } finally {
      setLoading(false);
    }
  };

  const handleKeyDown = (e) => {
    if (e.key === 'Enter') calculate();
  };

  return (
    <Container maxWidth="sm" sx={{ display: 'flex', alignItems: 'center', justifyContent: 'center', minHeight: '100vh' }}>
      <Paper elevation={4} sx={{ p: 4, width: '100%' }}>
        <Typography variant="h4" gutterBottom align="center">
          Calculator
        </Typography>

        <Box sx={{ display: 'flex', gap: 1, mb: 2 }}>
          <TextField
            fullWidth
            label="Expression"
            variant="outlined"
            value={expr}
            onChange={(e) => setExpr(e.target.value)}
            onKeyDown={handleKeyDown}
            placeholder="e.g. 2 + 3"
          />
          <Button
            variant="contained"
            onClick={calculate}
            disabled={loading}
            startIcon={loading ? <CircularProgress size={18} color="inherit" /> : <PlayArrowRoundedIcon />}
            sx={{ whiteSpace: 'nowrap', px: 3, borderRadius: 2, textTransform: 'none', fontWeight: 600, fontSize: '0.95rem' }}
          >
            Calculate
          </Button>
        </Box>

        {result !== null && <Alert severity="success" sx={{ mb: 2 }}>Result: {result}</Alert>}
        {error && <Alert severity="error" sx={{ mb: 2 }}>{error}</Alert>}

        {history.length > 0 && (
          <>
            <Typography variant="h6" sx={{ mt: 2 }}>History</Typography>
            <List sx={{ maxHeight: 250, overflow: 'auto' }}>
              {history.map((item, i) => (
                <ListItem key={i} divider>
                  <ListItemText primary={`${item.expr} = ${item.result}`} />
                </ListItem>
              ))}
            </List>
          </>
        )}
      </Paper>
    </Container>
  );
}

export default App;
