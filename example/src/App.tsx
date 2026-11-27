import { StyleSheet, View, Text } from 'react-native';
import { sweVersion } from 'react-native-swisseph';

export default function App() {
  return (
    <View style={styles.container}>
      <Text>Swiss Ephemeris: {sweVersion()}</Text>
    </View>
  );
}

const styles = StyleSheet.create({
  container: {
    flex: 1,
    alignItems: 'center',
    justifyContent: 'center',
  },
  box: {
    width: 60,
    height: 60,
    marginVertical: 20,
  },
});
